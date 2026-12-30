"""Tests for the gradual brake return after the gas (patch 0029).

    python3 tests/test_gas_handoff.py
"""
import importlib.util
import os
import random
import unittest

ROOT = os.path.join(os.path.dirname(__file__), "..", "sunnypilot", "openpilot")
spec = importlib.util.spec_from_file_location("gas_handoff", os.path.join(ROOT, "sunnypilot", "selfdrive", "controls", "lib", "gas_handoff.py"))
gas_handoff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gas_handoff)

DT = 0.05


def release(accel, leads=(), v_ego=17.0, seconds=3.0):
  """What comes out after letting go of the gas, with the planner asking for accel all along"""
  handoff = gas_handoff.GasHandoff(DT)
  for _ in range(20):
    handoff.update(True, accel, v_ego, list(leads))
  return [handoff.update(False, accel, v_ego, list(leads)) for _ in range(round(seconds / DT))]


class TestGasHandoff(unittest.TestCase):
  def test_nothing_changes_without_gas(self):
    handoff = gas_handoff.GasHandoff(DT)
    for accel in (-3.5, -1.0, 0.0, 1.5):
      self.assertEqual(handoff.update(False, accel, 20.0, []), accel)

  def test_brakes_return_gradually_and_in_full(self):
    for accel in (-0.6, -1.1, -1.9):
      out = release(accel)
      self.assertGreater(out[0], -0.35)
      self.assertEqual(sorted(out, reverse=True), out)
      full = next(i for i, a in enumerate(out) if a == accel) * DT
      self.assertLessEqual(full, gas_handoff.MAX_TIME + DT)
      self.assertEqual(set(out[round(full / DT):]), {accel})

  def test_hard_braking_is_never_delayed(self):
    self.assertEqual(release(-2.0)[0], -2.0)
    self.assertEqual(release(-3.5)[0], -3.5)

  def test_car_ahead_is_never_delayed(self):
    self.assertEqual(release(-1.0, [(15.0, 17.0)])[0], -1.0)       # under a second away
    self.assertEqual(release(-1.0, [(60.0, 0.0)])[0], -1.0)        # stopped ahead
    self.assertEqual(release(-1.0, [(90.0, 17.0), (15.0, 17.0)])[0], -1.0)
    self.assertGreater(release(-1.0, [(40.0, 16.0)])[0], -0.35)    # far and barely slower

  def test_stays_out_once_it_stepped_aside(self):
    handoff = gas_handoff.GasHandoff(DT)
    handoff.update(True, -1.0, 17.0, [])
    self.assertEqual(handoff.update(False, -2.5, 17.0, []), -2.5)
    self.assertEqual(handoff.update(False, -1.5, 17.0, []), -1.5)

  def test_never_brakes_harder_than_the_planner(self):
    rng = random.Random(0)
    handoff = gas_handoff.GasHandoff(DT)
    for _ in range(20000):
      accel = rng.uniform(-3.5, 2.0)
      out = handoff.update(rng.random() < 0.2, accel, rng.uniform(0, 35), [(rng.uniform(1, 100), rng.uniform(0, 35))] * rng.randint(0, 2))
      self.assertGreaterEqual(out, accel)
      self.assertLessEqual(out, max(accel, gas_handoff.START_ACCEL))


if __name__ == "__main__":
  unittest.main()
