#!/usr/bin/env python3
"""Replay every segment of one route, in order, through a candidate tree's panda safety (libsafety).

Run with PYTHONPATH=<tree>:<tree>/opendbc_repo so the candidate's opendbc is the one compiled:

  replay_safety_route.py <dir holding <route>--<n>/rlog.zst> <route>

Prints opendbc's replay summary (invalid rx, blocked tx, MADS mismatches) and whether the two redundant
safety copies ever diverged. Pointing PYTHONPATH at the running build's tree instead gives the baseline:
a blocked message that shows up in both is not something the candidate introduced.
"""
import glob
import os
import re
import sys

from opendbc.safety.tests.libsafety import libsafety_py
from opendbc.safety.tests.safety_replay.replay_drive import replay_drive
from openpilot.tools.lib.logreader import LogReader


def main():
  root, route = sys.argv[1], sys.argv[2]
  segs = sorted(glob.glob(os.path.join(root, f"{route}--*", "rlog.zst")),
                key=lambda p: int(re.search(r"--(\d+)/rlog", p).group(1)))
  if not segs:
    sys.exit(f"no segments for {route} under {root}")
  msgs = [m for s in segs for m in LogReader(s)]
  CP = next(m.carParams for m in msgs if m.which() == "carParams")
  CP_SP = next((m.carParamsSP for m in msgs if m.which() == "carParamsSP"), None)
  cfg = CP.safetyConfigs[-1]
  param_sp = CP_SP.safetyParam if CP_SP is not None else 0
  print(f"{route}: {len(segs)} segments, {CP.carFingerprint}, mode {cfg.safetyModel.raw} param {cfg.safetyParam} "
        f"altexp {CP.alternativeExperience} param_sp {param_sp}")
  replay_drive(msgs, cfg.safetyModel.raw, cfg.safetyParam, CP.alternativeExperience, param_sp)
  lib = libsafety_py.libsafety
  if hasattr(lib, "safety_redundancy_fault"):  # only builds with the A/B safety copies have it
    print(f"redundancy fault: {bool(lib.safety_redundancy_fault)}")


if __name__ == "__main__":
  main()
