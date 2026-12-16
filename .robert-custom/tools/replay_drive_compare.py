#!/usr/bin/env python3
"""Replay the car's own drive through a candidate build's card + controlsd + selfdrived and diff the result
against what the running build did on that drive.

Run from a built candidate tree (scons done, its .venv active), with PYTHONPATH=<tree>:<tree>/opendbc_repo:

  replay_drive_compare.py <seg0/rlog.zst> [<seg1/rlog.zst> ...] --car-params <copy of /data/params/d>

Start at segment 0 of a route: MADS engages on the main-cruise press, so a replay that starts mid-route
starts disengaged and never engages. Consecutive segments can be passed to cover a whole drive.

The logged inputs (CAN, modelV2, driver monitoring, ...) are fed in; selfdrived decides engagement, controlsd
computes the steering command, card turns it into CAN. Everything parsed from CAN should come out bit-exact;
the steering torque is where controller changes show up, so it is also broken down by speed band.

Copy params without CarParams* (they carry the VIN) and without secrets (keys, tokens, pairing).
"""
import argparse
import collections
import json
import os
import sys

import numpy as np

from openpilot.common.params import Params, ParamKeyType, ParamKeyFlag
from openpilot.selfdrive.test.process_replay.process_replay import get_custom_params_from_lr, replay_process_with_name
from openpilot.tools.lib.logreader import LogReader

PROCS = ["card", "controlsd", "selfdrived"]


def patch_harness_car_params():
  """process_replay's init callback writes CarParams straight from get_car(), skipping the two calls card makes
  before publishing (MADS alternativeExperience + car-specific SP params). Without them selfdrived sees a safety
  mismatch against the logged panda and never engages, which is a harness gap, not device behavior."""
  from opendbc.car.can_definitions import CanData
  from opendbc.car.car_helpers import get_car
  from opendbc.car.structs import car
  from openpilot.selfdrive.car.helpers import convert_to_capnp
  from openpilot.selfdrive.test.process_replay import process_replay as pr
  from openpilot.sunnypilot.mads.helpers import set_alternative_experience, set_car_specific_params
  orig = pr.get_car_params_callback

  def wrapped(rc, pm, msgs, fingerprint):
    params = Params()
    can_msgs = ([CanData(c.address, c.dat, c.src) for c in m.can] for m in msgs if m.which() == "can")
    cached = None
    if (raw := params.get("CarParamsCache")) is not None:
      with car.CarParams.from_bytes(raw) as c:
        cached = c
    CI = get_car(lambda wait_for_one=False: [next(can_msgs, [])], lambda _m: None, lambda obd: None,
                 params.get_bool("AlphaLongitudinalEnabled"), False, cached_params=cached)
    CP, CP_SP = CI.CP, CI.CP_SP
    CP.alternativeExperience = 0
    set_alternative_experience(CP, CP_SP, params)
    set_car_specific_params(CP, CP_SP, params)
    params.put("CarParams", CP.to_bytes(), block=True)
    params.put("CarParamsSP", convert_to_capnp(CP_SP).to_bytes(), block=True)

  for cfg in pr.CONFIGS:
    if cfg.init_callback is orig:
      cfg.init_callback = wrapped


def patch_harness_sp_routing():
  """Route sunnypilot's own messages between the three processes the way the device does. Upstream's replay
  configs only know openpilot's services, so MADS (selfdriveStateSP -> controlsd) never reaches lateral control."""
  from openpilot.selfdrive.test.process_replay import process_replay as pr
  extra = {
    "card":       ({"carControlSP", "longitudinalPlanSP"}, {"carParamsSP", "carStateSP"}),
    "controlsd":  ({"selfdriveStateSP", "radarState", "lateralDelay"}, {"carControlSP"}),
    "selfdrived": ({"modelDataV2SP", "longitudinalPlanSP"}, {"selfdriveStateSP", "onroadEventsSP"}),
  }
  for cfg in pr.CONFIGS:
    if cfg.proc_name in PROCS:
      cfg.timeout = 600  # long multi-segment runs on a small box
    if cfg.proc_name in extra:
      pubs, subs = extra[cfg.proc_name]
      cfg.pubs = list(dict.fromkeys(list(cfg.pubs) + sorted(pubs)))
      cfg.subs = list(dict.fromkeys(list(cfg.subs) + sorted(subs)))


# not settings: state the replay or the logs provide
SKIP_PREFIXES = ("Offroad_", "CarParams", "Calibration", "LiveParameters", "LiveTorqueParameters", "Updater", "Git",
                 "IsOnroad", "IsOffroad", "IsEngaged", "Version", "LastUpdate", "Bootlog", "CurrentBootlog", "AthenadPid")


def load_car_settings(path: str) -> dict:
  params = Params()
  backup = {k.decode() if isinstance(k, bytes) else k for k in params.all_keys(ParamKeyFlag.BACKUP)}
  out = {}
  for key in sorted(os.listdir(path)):
    if key.startswith(SKIP_PREFIXES) or key not in backup:
      continue
    raw = open(os.path.join(path, key), "rb").read()
    t = params.get_type(key)
    try:
      if t == ParamKeyType.BOOL:
        out[key] = raw == b"1"
      elif t == ParamKeyType.INT:
        out[key] = int(raw)
      elif t == ParamKeyType.FLOAT:
        out[key] = float(raw)
      elif t == ParamKeyType.STRING:
        out[key] = raw.decode()
      elif t == ParamKeyType.JSON:
        out[key] = json.loads(raw)
      else:
        out[key] = raw
    except Exception as e:  # a value the new build can't parse is itself a finding
      print(f"!! cannot decode {key}={raw[:40]!r} as {t}: {e}")
  return out


def by_type(msgs, which):
  return [m for m in msgs if m.which() == which]


TOL_NS = 6_000_000  # replay stamps outputs at input time + modeled processing time


def align(t_old, t_new):
  """index into t_new nearest each t_old, or -1 when nothing is within TOL_NS"""
  t_old, t_new = np.asarray(t_old), np.asarray(t_new)
  if len(t_new) == 0:
    return np.full(len(t_old), -1)
  i = np.clip(np.searchsorted(t_new, t_old), 1, len(t_new) - 1)
  left, right = t_new[i - 1], t_new[i]
  j = np.where(np.abs(t_old - left) <= np.abs(right - t_old), i - 1, i)
  return np.where(np.abs(t_new[j] - t_old) <= TOL_NS, j, -1)


def sendcan_streams(msgs):
  streams = collections.defaultdict(list)
  for m in by_type(msgs, "sendcan"):
    for c in m.sendcan:
      streams[(c.address, c.src)].append((m.logMonoTime, bytes(c.dat)))
  return streams


def sequence_matches(pa, pb, span, offset):
  return sum(pa[k] == pb[k + offset] for k in span if 0 <= k + offset < len(pb))


def compare_sendcan(old, new):
  rows = []
  for key in sorted(set(old) | set(new)):
    a, b = old.get(key, []), new.get(key, [])
    j = align([t for t, _ in a], [t for t, _ in b])
    pairs = [(a[k][1], b[jj][1]) for k, jj in enumerate(j) if jj >= 0]
    same = sum(x == y for x, y in pairs)
    row = {"addr": hex(key[0]), "bus": key[1], "logged": len(a), "replayed": len(b), "matched": len(pairs),
           "identical_pct": round(100.0 * same / len(pairs), 2) if pairs else None}
    if len(pairs) < 0.9 * len(a) and a and b:
      # sent on a different frame phase (the replayed card starts earlier than the device did): line up by order
      pa, pb = [d for _, d in a], [d for _, d in b]
      span = range(min(100, len(pa) // 4), len(pa) - min(100, len(pa) // 4))
      best = max(range(-200, 201), key=lambda o: sequence_matches(pa, pb, span, o))
      n = sum(1 for k in span if 0 <= k + best < len(pb))
      row["sequence_offset"] = best
      row["sequence_identical_pct"] = round(100.0 * sequence_matches(pa, pb, span, best) / n, 2) if n else None
    rows.append(row)
  return rows


BANDS = [(0, 6, "<13 mph"), (6, 15, "13-34 mph"), (15, 25, "34-56 mph"), (25, 99, ">56 mph")]


def torque_by_speed(lr, out):
  """steering command sent to the car on frames where lateral was active in both, by speed band"""
  (tc, lat), (tb, lat_b) = series(lr, "carControl", lambda x: x.latActive), series(out, "carControl", lambda x: x.latActive)
  (to, tq_old), (tn, tq_new) = (series(lr, "carOutput", lambda x: x.actuatorsOutput.torque),
                                series(out, "carOutput", lambda x: x.actuatorsOutput.torque))
  (ts, v), (_, pressed) = series(lr, "carState", lambda x: x.vEgo), series(lr, "carState", lambda x: x.steeringPressed)
  jb, jo, jn, js = align(tc, tb), align(tc, to), align(tc, tn), align(tc, ts)
  ok = (lat > 0) & (jb >= 0) & (jo >= 0) & (jn >= 0) & (js >= 0)
  ok[ok] &= lat_b[jb[ok]] > 0
  ok[ok] &= pressed[js[ok]] == 0
  a, b, speed = tq_old[jo[ok]], tq_new[jn[ok]], v[js[ok]]

  def flips(x):
    big = x[np.abs(x) > 0.5]
    return int(np.sum(np.diff(np.sign(big)) != 0))
  rows = []
  for lo, hi, name in BANDS:
    m = (speed >= lo) & (speed < hi)
    if m.sum() < 20:
      continue
    x, y = a[m], b[m]
    rows.append({"band": name, "frames": int(m.sum()),
                 "mean_abs_torque": [round(float(np.abs(x).mean()), 3), round(float(np.abs(y).mean()), 3)],
                 "pct_at_limit": [round(100 * float((np.abs(x) > 0.99).mean()), 1), round(100 * float((np.abs(y) > 0.99).mean()), 1)],
                 "full_lock_flips": [flips(x), flips(y)],
                 "corr": round(float(np.corrcoef(x, y)[0, 1]), 3) if x.std() > 0 and y.std() > 0 else None,
                 "mean_abs_diff": round(float(np.abs(x - y).mean()), 3)})
  return rows


def series(msgs, which, getter):
  ms = by_type(msgs, which)
  return np.array([m.logMonoTime for m in ms]), np.array([getter(getattr(m, which)) for m in ms], dtype=float)


def compare_series(name, old, new, mask_old=None):
  (ta, a), (tb, b) = old, new
  j = align(ta, tb)
  ok = j >= 0
  if mask_old is not None:
    ok &= mask_old
  if not ok.any():
    return {"field": name, "logged": len(a), "replayed": len(b), "matched": 0}
  d = np.abs(a[ok] - b[j[ok]])
  out = {"field": name, "matched": int(ok.sum()), "max_abs_diff": round(float(d.max()), 4),
         "mean_abs_diff": round(float(d.mean()), 4), "pct_equal": round(100.0 * float((d < 1e-6).mean()), 2)}
  if len(d) > 2 and np.std(a[ok]) > 0 and np.std(b[j[ok]]) > 0:
    out["corr"] = round(float(np.corrcoef(a[ok], b[j[ok]])[0, 1]), 4)
  return out


def events(msgs):
  c = collections.Counter()
  for m in by_type(msgs, "onroadEvents"):
    for e in m.onroadEvents:
      c[str(e.name)] += 1
  return c


def alerts(msgs):
  c = collections.Counter()
  for m in by_type(msgs, "selfdriveState"):
    ss = m.selfdriveState
    if ss.alertText1 or ss.alertText2:
      c[f"{ss.alertText1} | {ss.alertText2}"] += 1
  return c


def main():
  ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  ap.add_argument("rlog", nargs="+", help="one or more consecutive segment rlogs")
  ap.add_argument("--car-params", required=True)
  ap.add_argument("--json")
  ap.add_argument("--dump", help="write the replayed messages here (concatenated capnp events)")
  args = ap.parse_args()

  from openpilot.selfdrive.test.process_replay import process_replay as pr
  patch_harness_sp_routing()
  keep = {"initData", "carParams", "carParamsSP", "sentinel", "sendcan", "can", "pandaStates", "onroadEvents"}
  for cfg in pr.CONFIGS:
    if cfg.proc_name in PROCS:
      keep |= set(cfg.pubs) | set(cfg.subs)
  lr = [m for r in args.rlog for m in LogReader(r) if m.which() in keep]
  settings = load_car_settings(args.car_params)
  custom = {**get_custom_params_from_lr(lr, "first"), **settings}
  print(f"segments {len(args.rlog)}: {len(lr)} msgs, {len(settings)} car settings applied")

  patch_harness_car_params()
  out = replay_process_with_name(PROCS, lr, custom_params=custom, disable_progress=True)

  if args.dump:
    with open(args.dump, "wb") as f:
      for m in out:
        f.write(m.as_builder().to_bytes())
  ss_old, ss_new = by_type(lr, "selfdriveState"), by_type(out, "selfdriveState")
  report = {
    "segment": ",".join(os.path.basename(os.path.dirname(r)) for r in args.rlog),
    "car_fingerprint": next((m.carParams.carFingerprint for m in out if m.which() == "carParams"), None),
    "enabled_frames": {"logged": sum(m.selfdriveState.enabled for m in ss_old),
                       "replayed": sum(m.selfdriveState.enabled for m in ss_new)},
    "lat_active_frames": {"logged": sum(m.carControl.latActive for m in by_type(lr, "carControl")),
                          "replayed": sum(m.carControl.latActive for m in by_type(out, "carControl"))},
    "series": [
      compare_series("carControl.latActive", series(lr, "carControl", lambda x: x.latActive),
                     series(out, "carControl", lambda x: x.latActive)),
      compare_series("carOutput.actuatorsOutput.torque", series(lr, "carOutput", lambda x: x.actuatorsOutput.torque),
                     series(out, "carOutput", lambda x: x.actuatorsOutput.torque)),
      compare_series("carState.vEgo", series(lr, "carState", lambda x: x.vEgo), series(out, "carState", lambda x: x.vEgo)),
      compare_series("carState.cruiseState.available", series(lr, "carState", lambda x: x.cruiseState.available),
                     series(out, "carState", lambda x: x.cruiseState.available)),
    ],
    "torque_by_speed (logged, replayed)": torque_by_speed(lr, out),
    "sendcan": compare_sendcan(sendcan_streams(lr), sendcan_streams(out)),
    "events_logged": dict(events(lr)),
    "events_replayed": dict(events(out)),
    "alerts_logged": dict(alerts(lr)),
    "alerts_replayed": dict(alerts(out)),
  }
  text = json.dumps(report, indent=1, default=str)
  print(text)
  if args.json:
    open(args.json, "w").write(text)


if __name__ == "__main__":
  sys.exit(main())
