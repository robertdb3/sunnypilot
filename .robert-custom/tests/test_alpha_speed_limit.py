"""Tests for the set speed that follows the limit in Alpha (patch 0027).

    python3 tests/test_alpha_speed_limit.py

The controller and Speed Limit Assist need compiled imports, so their part is checked in the source.
"""
import importlib.util
import unittest
from pathlib import Path
from types import SimpleNamespace as NS

SP = Path(__file__).resolve().parent.parent / "sunnypilot/openpilot/sunnypilot/selfdrive"
ICBM = SP / "car/intelligent_cruise_button_management"
spec = importlib.util.spec_from_file_location("icbm_helpers", ICBM / "helpers.py")
helpers = importlib.util.module_from_spec(spec)
spec.loader.exec_module(helpers)


def car(**kwargs):
  return NS(**({"brand": "subaru", "openpilotLongitudinalControl": True, "pcmCruise": True, "flags": 16} | kwargs))


class TestAlphaSpeedLimit(unittest.TestCase):
  def test_only_preglobal_subaru_with_openpilot_long(self):
    self.assertTrue(helpers.presses_with_openpilot_long(car()))
    for other in ({"brand": "toyota"}, {"openpilotLongitudinalControl": False}, {"pcmCruise": False}, {"flags": 0}):
      self.assertFalse(helpers.presses_with_openpilot_long(car(**other)), other)

  def test_preglobal_flag_matches_opendbc(self):
    values = (SP.parents[2] / "opendbc_repo/opendbc/car/subaru/values.py").read_text()
    self.assertIn("  PREGLOBAL = 16\n", values)

  def test_presses_need_assist_mode(self):
    source = (ICBM / "controller.py").read_text()
    self.assertIn('self.follow_limit = self.params.get("SpeedLimitMode", return_default=True) == SpeedLimitMode.assist', source)
    self.assertIn("(self.follow_limit or not self.with_long)", source)

  def test_never_asks_for_a_high_set_speed(self):
    assist = (SP / "controls/lib/speed_limit/speed_limit_assist.py").read_text()
    self.assertIn("CP.pcmCruise and not self.limit_in_set_speed", assist)
    self.assertIn("if self._has_speed_limit and not self.limit_in_set_speed:", assist)
    self.assertIn("CP.pcmCruise and not presses_with_openpilot_long(CP):", (SP / "selfdrived/events.py").read_text())


if __name__ == "__main__":
  unittest.main(verbosity=2)
