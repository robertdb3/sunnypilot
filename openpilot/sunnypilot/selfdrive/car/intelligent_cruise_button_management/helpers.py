"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
def get_minimum_set_speed(is_metric: bool) -> int:
  return 30 if is_metric else 20


def presses_with_openpilot_long(CP) -> bool:
  """Preglobal Subaru with openpilot longitudinal: EyeSight's cruise stays on underneath and keeps the set speed, so
  the buttons still work. The set speed is openpilot's maximum, and pressing keeps it at the speed limit."""
  return CP.brand == "subaru" and CP.openpilotLongitudinalControl and CP.pcmCruise and bool(CP.flags & 16)  # SubaruFlags.PREGLOBAL
