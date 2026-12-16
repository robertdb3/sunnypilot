#!/usr/bin/env python3
"""Boot a candidate tree's param handling on a copy of the car's /data/params/d, without the car.

Run from a built candidate tree with PYTHONPATH=<tree>:<tree>/opendbc_repo:

  check_param_upgrade.py <copy of /data/params/d> [<rlog with the running build's carParams>]

Runs what manager_init does to params (sunnypilot migration, then defaults) on a scratch copy and reports
keys the candidate no longer knows, values it can't read, and anything the migration changed. With an rlog,
also checks that torqued restores the learned Self-Tune cache (LiveTorqueParameters) under the candidate's
CarParams instead of discarding it, which would restart learning from the offline values.
"""
import os
import shutil
import sys

os.environ.setdefault("OPENPILOT_PREFIX", "param_upgrade_check")

from openpilot.common.params import Params

WATCH = ["EnforceTorqueControl", "TorqueControlTune", "LateralJerkTorqueController", "LiveTorqueParamsToggle",
         "LiveTorqueParamsRelaxedToggle", "Mads", "MadsSteeringMode", "MadsUnifiedEngagementMode", "MadsMainCruiseAllowed",
         "SubaruStopAndGo", "SubaruStopAndGoManualParkingBrake", "IntelligentCruiseButtonManagement",
         "AlphaLongitudinalEnabled", "LongitudinalPersonality"]


def main():
  src = sys.argv[1]
  p = Params()  # OPENPILOT_PREFIX makes this a scratch store that torqued below also reads
  dest = os.path.realpath(p.get_param_path())
  os.makedirs(dest, exist_ok=True)
  empty(dest)
  try:
    known = {k.decode() if isinstance(k, bytes) else k for k in p.all_keys()}
    car = sorted(os.listdir(src))
    for k in car:
      shutil.copy(os.path.join(src, k), os.path.join(dest, k))
    print(f"{len(car)} keys from the car; unknown to the candidate (left on disk, never read): "
          f"{[k for k in car if k not in known]}")

    before = {k: p.get(k) for k in car if k in known}
    print("on disk but unreadable as the candidate's type:", [k for k, v in before.items() if v is None])

    from openpilot.sunnypilot.system.params_migration import run_migration
    run_migration(p)
    for k in p.all_keys():
      if (dv := p.get_default_value(k)) is not None and p.get(k) is None:
        p.put(k, dv, block=True)  # put() is asynchronous by default
    changed = {k: (before[k], p.get(k)) for k in before if p.get(k) != before[k] and not isinstance(before[k], bytes)}
    print("changed by migration/defaults:", changed or "nothing")
    for k in WATCH:
      print(f"  {k} = {p.get(k) if k in known else 'NOT A KEY'}")

    if len(sys.argv) > 2 and "LiveTorqueParameters" in car:
      check_self_tune_cache(p, sys.argv[2])
  finally:
    empty(dest)


def empty(path: str):
  for name in os.listdir(path):
    full = os.path.join(path, name)
    shutil.rmtree(full) if os.path.isdir(full) and not os.path.islink(full) else os.remove(full)


def check_self_tune_cache(p: Params, rlog: str):
  from opendbc.car.structs import car
  from openpilot.cereal import log
  from openpilot.selfdrive.locationd.torqued import TorqueEstimator
  from openpilot.tools.lib.logreader import LogReader
  # On the first boot card copies the running build's CarParamsPersistent to CarParamsPrevRoute, and torqued
  # compares it with the candidate's CarParams. The running build's logged carParams stand in for both here;
  # replay_drive_compare.py is what shows the candidate generates the same torque tune for this car.
  data = next(m for m in LogReader(rlog) if m.which() == "carParams").carParams.as_builder().to_bytes()
  p.put("CarParamsPrevRoute", data, block=True)
  with log.Event.from_bytes(p.get("LiveTorqueParameters")) as e:
    c = e.lateralTorqueParameters
    print(f"Self-Tune cache on the car: valid {c.valid}, latAccelFactor {c.latAccelFactorFiltered:.3f}, "
          f"friction {c.frictionCoefficientFiltered:.3f}, {len(c.points)} points")
  with car.CarParams.from_bytes(data) as CP:
    est = TorqueEstimator(CP)
  print(f"candidate torqued restored: latAccelFactor {float(est.filtered_params['latAccelFactor'].x):.3f}, "
        f"friction {float(est.filtered_params['frictionCoefficient'].x):.3f}, "
        f"{len(est.filtered_points.get_points())} points, use_params {est.use_params}")


if __name__ == "__main__":
  main()
