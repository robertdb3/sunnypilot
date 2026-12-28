#!/usr/bin/env python3
"""The set speed and arrow the onroad screen shows when the car owns the set speed.

    SUNNYPILOT=<built tree> python tests/test_car_set_speed.py

The numbers in test_logged_engagement are a real button manager run on the Outback: 55 limit, 63 target,
set speed 48 -> 65. openpilot's own copy of the set speed stayed at 255 (unset) throughout, so upstream's
arrow pointed down while the car went up.
"""
import importlib.util
import os
import unittest
from pathlib import Path
from types import SimpleNamespace as NS

ROOT = Path(os.environ.get("SUNNYPILOT", Path(__file__).resolve().parent.parent / "sunnypilot")) / "openpilot"
UI = ROOT / "selfdrive/ui"

spec = importlib.util.spec_from_file_location("car_set_speed", UI / "sunnypilot/onroad/car_set_speed.py")
css = importlib.util.module_from_spec(spec)
spec.loader.exec_module(css)

MPH = 0.44704
OUTBACK = NS(brand="subaru", pcmCruise=True)
ICBM, STOCK = NS(pcmCruiseSpeed=False), NS(pcmCruiseSpeed=True)


def car_state(mph, v_cruise_cluster=255., available=True):
  return NS(vCruiseCluster=v_cruise_cluster, cruiseState=NS(speedCluster=mph * MPH, available=available))


class TestSetSpeed(unittest.TestCase):
  def test_shows_the_cars_set_speed_not_the_frozen_copy(self):
    for frozen in (255., 72.4):
      self.assertAlmostEqual(css.set_speed_kph(car_state(65, frozen), OUTBACK, ICBM) * 0.621371, 65, places=1)

  def test_unset(self):
    self.assertEqual(css.set_speed_kph(car_state(0), OUTBACK, ICBM), css.SET_SPEED_NA)
    self.assertEqual(css.set_speed_kph(car_state(65, available=False), OUTBACK, ICBM), css.SET_SPEED_NA)

  def test_everything_else_keeps_upstreams_value(self):
    for CP, CP_SP in ((OUTBACK, STOCK), (NS(brand="hyundai", pcmCruise=True), ICBM), (NS(brand="subaru", pcmCruise=False), ICBM), (None, ICBM), (OUTBACK, None)):
      self.assertEqual(css.set_speed_kph(car_state(65, 100.), CP, CP_SP), 100.)

  def test_subaru_still_reports_no_cruise_buttons(self):
    # the reason for all this; if upstream starts reporting them, its own set speed works and this can go
    source = (ROOT.parent / "opendbc_repo/opendbc/car/subaru/carstate.py").read_text()
    self.assertNotIn("buttonEvents", source)


class TestMotion(unittest.TestCase):
  def run_log(self, rows):
    motion = css.SetSpeedMotion()
    return [motion.update(enabled, speed, requested, t) for t, enabled, speed, requested in rows]

  def test_logged_engagement(self):
    rows = [(356.02, True, 0, 0), (356.16, True, 48, 0), (357.72, True, 48, 1), (357.86, True, 50, 1), (358.01, True, 55, 1),
            (358.16, True, 60, 1), (358.31, True, 65, 0), (358.33, True, 65, -1), (359.5, True, 65, -1), (361.57, True, 65, -1), (380., True, 65, -1)]
    self.assertEqual(self.run_log(rows), [0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0])

  def test_down(self):
    self.assertEqual(self.run_log([(0., True, 65, -1), (.2, True, 60, -1), (.4, True, 55, 0), (2.5, True, 55, 0)]), [0, -1, -1, 0])

  def test_a_request_alone_shows_nothing(self):
    self.assertEqual(set(self.run_log([(t, True, 65, -1) for t in range(40)])), {0})

  def test_the_drivers_presses_show_nothing(self):
    self.assertEqual(self.run_log([(0., True, 60, 0), (1., True, 65, 0)]), [0, 0])
    self.assertEqual(self.run_log([(0., True, 60, -1), (1., True, 65, -1)]), [0, 0], "driver pressing against the manager")
    self.assertEqual(self.run_log([(0., True, 60, 1), (.1, True, 65, 0), (.9, True, 60, 0)]), [0, 1, 0], "driver undoing its last press")

  def test_disengaging_clears(self):
    self.assertEqual(self.run_log([(0., True, 60, 1), (.1, True, 65, 1), (.2, False, 65, 0), (.3, True, 70, 0)]), [0, 1, 0, 0])


class TestWiring(unittest.TestCase):
  def test_both_renderers_use_it(self):
    for name in ("hud_renderer.py", "speed_limit.py"):
      self.assertIn("set_speed_kph(", (UI / "sunnypilot/onroad" / name).read_text(), name)


if __name__ == "__main__":
  unittest.main(verbosity=2)
