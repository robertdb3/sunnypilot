"""Tests for Outback openpilot longitudinal (patch 0020).

    python3 tests/test_outback_long.py

Drives the real opendbc Subaru CarInterface from the candidate tree on synthetic CAN. The PR's own controller tests
run here too, once with its engine and once with this car's.

What has to stay true:
  - toggle off, or an engine nobody measured: the car's CAN output is the stock set, and safety gets no LONG flag
  - this car's engine gets its own tune, and the PR's engine is untouched by the additions
  - with openpilot longitudinal, ICBM never presses a button near a stop (0027)
  - the screen and openpilot's cruise use the true speed, and vEgo stays raw: the steering tune is built on it (0030)
  - a mild slow-down doesn't shut the throttle, which this car would answer with twice the deceleration asked for
"""
import os
import sys
import unittest
from types import SimpleNamespace
from unittest.mock import patch

REPO = os.path.join(os.path.dirname(__file__), "..", "sunnypilot")
sys.path.insert(0, os.path.join(REPO, "opendbc_repo"))

from opendbc.can import CANPacker  # noqa: E402
from opendbc.car import Bus, gen_empty_fingerprint, structs  # noqa: E402
from opendbc.car.subaru import carcontroller  # noqa: E402
from opendbc.car.subaru.carstate import WHEEL_SPEED_OVER_TRUE  # noqa: E402
from opendbc.car.subaru.interface import CarInterface  # noqa: E402
from opendbc.car.subaru.longitudinal import LONG_TUNE, THROTTLE_INACTIVE, THROTTLE_MIN, LongController, interp  # noqa: E402
from opendbc.car.subaru.values import CAR, DBC, SubaruSafetyFlags  # noqa: E402

# car_helpers loads every brand, and some need packages the build doesn't install. The PR's tests only use Subarus.
with patch.dict(sys.modules, {"opendbc.car.car_helpers": SimpleNamespace(interfaces=dict.fromkeys(CAR, CarInterface))}):
  from opendbc.car.subaru.tests import test_subaru as upstream  # noqa: E402

OUTBACK = CAR.SUBARU_OUTBACK_PREGLOBAL_2018
THIS_ENGINE = b'\xb5"@p\x07'
PR_ENGINE = b'\xc4"@0\x07'
ES_BRAKE, ES_DISTANCE, ES_STATUS, ES_LKAS, BRAKE_TYPE, THROTTLE = 0x160, 0x161, 0x162, 0x164, 0xD3, 0x140


def interface(alpha_long, engine=THIS_ENGINE):
  fp = gen_empty_fingerprint()
  fw = [structs.CarParams.CarFw(ecu=structs.CarParams.Ecu.engine, fwVersion=engine)]
  CP = CarInterface.get_params(OUTBACK, fp, fw, alpha_long=alpha_long, is_release=False, docs=False)
  CP_SP = CarInterface.get_params_sp(CP, OUTBACK, fp, fw, alpha_long=alpha_long, is_release_sp=False, docs=False)
  return CarInterface(CP, CP_SP)


def tune_for(engine):
  return next(t for t in LONG_TUNE[OUTBACK] if engine in t.engine_fw)


def drive(CI, frames=100):
  CC = structs.CarControl(enabled=True, longActive=True, actuators=structs.CarControl.Actuators(accel=0.5)).as_reader()
  sent = set()
  for i in range(frames):
    CI.update([(i * 10_000_000, [])])
    sent |= {(addr, bus) for addr, _, bus in CI.apply(CC, structs.CarControlSP(), i * 10_000_000)[1]}
  return sent


class TestAvailability(unittest.TestCase):
  def test_toggle_off_is_stock(self):
    CI = interface(alpha_long=False)
    self.assertTrue(CI.CP.alphaLongitudinalAvailable)
    self.assertFalse(CI.CP.openpilotLongitudinalControl)
    self.assertFalse(CI.CP.safetyConfigs[0].safetyParam & SubaruSafetyFlags.LONG)
    self.assertIsNone(CI.CC.long)
    self.assertEqual({(ES_LKAS, 0), (ES_DISTANCE, 0)}, drive(CI))

  def test_unmeasured_engine_stays_stock(self):
    CI = interface(alpha_long=True, engine=b"other")
    self.assertFalse(CI.CP.alphaLongitudinalAvailable)
    self.assertFalse(CI.CP.safetyConfigs[0].safetyParam & SubaruSafetyFlags.LONG)
    self.assertIsNone(CI.CC.long)

  def test_each_engine_gets_its_own_tune(self):
    for engine in (THIS_ENGINE, PR_ENGINE):
      self.assertIs(tune_for(engine), interface(alpha_long=True, engine=engine).CC.long.tune)


class TestIcbm(unittest.TestCase):
  def allowed(self, alpha_long, v_ego):
    CI = interface(alpha_long)
    CI.CC.main_cruise = SimpleNamespace(update=lambda *a: None, should_restore=lambda *a: False, mocked_press=lambda *a: None)
    CI.update([(0, [])])
    CI.CS.out = structs.CarState(vEgo=v_ego)
    CC = structs.CarControl(enabled=True, longActive=True).as_reader()
    with patch.object(carcontroller.IntelligentCruiseButtonManagementInterface, "button_for", return_value=0) as button_for:
      CI.CC.update(CC, structs.CarControlSP(), CI.CS, 0)
    button_for.assert_called_once()  # always asked, so it sees every press the driver makes
    return button_for.call_args.kwargs["allowed"]

  def test_presses_with_openpilot_longitudinal_only_when_moving(self):
    for v_ego, alpha in ((0., False), (4., False), (5., True), (30., True)):
      self.assertEqual(alpha, self.allowed(True, v_ego), v_ego)
      self.assertTrue(self.allowed(False, v_ego), v_ego)


class TestThisEngine(unittest.TestCase):
  def command(self, engine, accel, v_ego):
    long = LongController(tune_for(engine))
    for _ in range(300):
      long.update_actuators(accel, v_ego, False)
    return long

  def test_mild_slowdown_keeps_some_throttle(self):
    tune = tune_for(THIS_ENGINE)
    for v_ego in (15., 20., 30., 35.):
      long = self.command(THIS_ENGINE, -0.2, v_ego)
      self.assertGreater(long.throttle, THROTTLE_INACTIVE)
      self.assertLess(long.throttle, interp(v_ego, tune.throttle_hold))
      self.assertEqual(0, long.brake)

  def test_real_braking_shuts_the_throttle(self):
    for v_ego in (5., 15., 30.):
      long = self.command(THIS_ENGINE, -1.5, v_ego)
      self.assertEqual(THROTTLE_MIN, long.throttle)
      self.assertGreater(long.brake, 0)

  def test_throttle_falls_and_brake_rises_with_the_request(self):
    for v_ego in (10., 13., 15., 20., 30., 35.):
      cmds = [self.command(THIS_ENGINE, a / 20, v_ego) for a in range(20, -71, -2)]
      throttle, brake = [c.throttle for c in cmds], [c.brake for c in cmds]
      self.assertEqual(sorted(throttle, reverse=True), throttle, v_ego)
      self.assertEqual(sorted(brake), brake, v_ego)
      self.assertEqual(600, brake[-1])

  def test_pr_engine_has_no_shut_point(self):
    for v_ego in (0., 10., 20., 35.):
      self.assertEqual(THROTTLE_MIN, interp(v_ego, tune_for(PR_ENGINE).throttle_shut))


OVER = WHEEL_SPEED_OVER_TRUE[CAR.SUBARU_OUTBACK_PREGLOBAL_2018]
MPH = 0.44704


def state(alpha_long, wheel_kph=80.0, set_mph=45):
  CI = interface(alpha_long)
  packer = CANPacker(DBC[CAR.SUBARU_OUTBACK_PREGLOBAL_2018][Bus.pt])
  for i in range(300):
    msgs = [packer.make_can_msg("Wheel_Speeds", 0, dict.fromkeys(("FL", "FR", "RL", "RR"), wheel_kph)),
            packer.make_can_msg("Dash_State2", 0, {"UNITS": 1}),
            packer.make_can_msg("ES_DashStatus", 2, {"Cruise_Set_Speed": set_mph})]
    CS, _ = CI.update([(i * 10_000_000, msgs)])
  return CS


class TestTrueSpeed(unittest.TestCase):
  def test_screen_shows_the_true_speed_and_vego_is_untouched(self):
    for alpha_long in (False, True):
      CS = state(alpha_long)
      self.assertAlmostEqual(CS.vEgo, 80 / 3.6, delta=0.05)
      self.assertAlmostEqual(CS.vEgoCluster, 80 / 3.6 / OVER, delta=0.05)

  def test_set_speed_reads_as_the_dash_shows_it(self):
    for alpha_long in (False, True):
      self.assertAlmostEqual(state(alpha_long).cruiseState.speedCluster / MPH, 45, delta=0.1)

  def test_only_openpilot_longitudinal_aims_at_the_corrected_speed(self):
    self.assertAlmostEqual(state(False).cruiseState.speed / MPH, 45, delta=0.1)
    self.assertAlmostEqual(state(True).cruiseState.speed / MPH, 45 * OVER, delta=0.1)

  def test_no_set_speed_stays_none(self):
    self.assertEqual(state(True, set_mph=0).cruiseState.speed, 0)


class TestPrSuite(upstream.TestSubaruPreglobalLong):
  """The PR's controller tests, with its engine"""


class TestPrSuiteThisEngine(upstream.TestSubaruPreglobalLong):
  """The PR's controller tests, with this car's engine"""
  def setUp(self):
    p = patch.dict(LONG_TUNE, {OUTBACK: (tune_for(THIS_ENGINE),)})
    p.start()
    self.addCleanup(p.stop)
    super().setUp()


class TestPrTables(upstream.TestSubaruLongTune):
  """Availability, table shape, and under 2 m/s^2 at the safety limit, for every engine"""


if __name__ == "__main__":
  unittest.main()
