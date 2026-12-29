#!/usr/bin/env python3
"""Slowing for curves through the cruise buttons: when it lowers the target, how far, and when it puts it back."""
import importlib.util
import math
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent / "sunnypilot"
ICBM = ROOT / "openpilot/sunnypilot/selfdrive/car/intelligent_cruise_button_management"
PORT = ROOT / "opendbc_repo/opendbc/sunnypilot/car/subaru/icbm.py"

_spec = importlib.util.spec_from_file_location("curve_slowdown", ICBM / "curve_slowdown.py")
curve = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(curve)

DT = 0.01
STRAIGHT = 0.1


def run(c, seconds, pred, v_ego=68.0, limit=63, enabled=True, metric=False):
  out = [c.update(enabled, limit, v_ego, pred, metric) for _ in range(round(seconds / DT))]
  return out[-1]


class TestCurveSlowdown(unittest.TestCase):
  def setUp(self):
    self.c = curve.CurveSlowdown(DT)

  def test_straight_road_and_gentle_curves_change_nothing(self):
    for pred in (0.0, STRAIGHT, 1.0, 1.5):
      self.assertIsNone(run(self.c, 10, pred))

  def test_the_i75_curve(self):
    """2026-12-28, 68 mph on the dash with cruise at 65: 2.3 predicted about 5 s before the sharp part, then 2.7"""
    self.assertEqual(run(self.c, 2, 2.3), 60)
    self.assertEqual(run(self.c, 2, 2.7), 55)

  def test_a_blip_is_ignored(self):
    run(self.c, 5, STRAIGHT)
    self.assertIsNone(run(self.c, 0.2, 4.0))
    self.assertIsNone(run(self.c, 5, STRAIGHT))

  def test_never_drops_more_than_ten(self):
    self.assertEqual(run(self.c, 5, 9.0), 55)
    self.assertEqual(run(curve.CurveSlowdown(DT), 5, 9.0, v_ego=78, limit=74), 65)

  def test_never_raises_the_target(self):
    for limit in range(20, 91):
      for v_ego in range(30, 91, 5):
        for pred in (STRAIGHT, 1.0, 2.0, 3.0, 6.0):
          target = run(curve.CurveSlowdown(0.1), 1, pred, v_ego=v_ego, limit=limit)
          if target is not None:
            self.assertLess(target, curve.nearest_step(limit))
            self.assertGreaterEqual(target, curve.nearest_step(limit) - curve.MAX_DROP)
            self.assertEqual(target % 5, 0)

  def test_restores_only_after_the_road_has_been_clear(self):
    run(self.c, 2, 2.7)
    self.assertEqual(run(self.c, curve.RELEASE_TIME - 0.5, STRAIGHT, v_ego=58), 55)
    self.assertEqual(run(self.c, 1, 2.0, v_ego=58), 55)   # the next bend of the same group
    self.assertEqual(run(self.c, curve.RELEASE_TIME - 0.5, STRAIGHT, v_ego=58), 55)
    self.assertIsNone(run(self.c, 1, STRAIGHT, v_ego=58))

  def test_low_speed_is_left_alone(self):
    self.assertIsNone(run(self.c, 5, 4.0, v_ego=35, limit=40))

  def test_no_limit_or_switched_off_forgets_the_curve(self):
    for change in ({"limit": 0}, {"enabled": False}):
      run(self.c, 2, 2.5)
      self.assertIsNone(run(self.c, DT, 2.5, **change))

  def test_bad_numbers_are_not_a_curve(self):
    for pred in (math.nan, math.inf):
      self.assertIsNone(run(self.c, 2, pred))

  def test_metric(self):
    self.assertEqual(run(self.c, 2, 2.5, v_ego=110, limit=100, metric=True), 95)


class TestWiring(unittest.TestCase):
  """The controller needs compiled imports, so check what it hands over instead."""

  def test_only_ever_lowers_and_marks_the_target(self):
    source = (ICBM / "controller.py").read_text()
    self.assertIn("curve_target is not None and curve_target < self.v_target", source)
    self.assertIn("self.v_target_published = curve_target + CURVE_MARK", source)
    self.assertIn("vision.enabled and CS.cruiseState.enabled", source)
    selfdrived = (ROOT / "openpilot/selfdrive/selfdrived/selfdrived.py").read_text()
    self.assertIn("icbm.vTarget = self.icbm.v_target_published", selfdrived)

  def test_the_port_uses_the_same_mark(self):
    self.assertIn(f"\nCURVE_MARK = {curve.CURVE_MARK}\n", PORT.read_text())


if __name__ == "__main__":
  unittest.main(verbosity=2)
