"""Tests for preglobal Subaru ICBM button selection.

    python3 tests/test_subaru_icbm.py

Stubs the opendbc structs the module imports so this runs on plain python3 with no compiled
dependencies, matching the other suites in this repo.

The centrepiece is TestNoOscillation. The shared ICBM controller stops on crossing rather than
proximity, which with this car's coarse step would hunt between two set speeds forever; the
Subaru interface only presses when a press strictly reduces the error, and that has to stay true.
"""
import os
import sys
import types
import unittest

REPO = os.path.join(os.path.dirname(__file__), "..", "sunnypilot")

class _SendButtonState:
  none, increase, decrease = 0, 1, 2


def _install_stubs():
  car = types.ModuleType("opendbc.car")
  car.DT_CTRL = 0.01

  class _ICBMStruct:
    SendButtonState = _SendButtonState

  class _Structs:
    IntelligentCruiseButtonManagement = _ICBMStruct

  car.structs = _Structs
  sys.modules["opendbc.car"] = car

  base = types.ModuleType("opendbc.sunnypilot.car.intelligent_cruise_button_management_interface_base")

  class _Base:
    def __init__(self, CP, CP_SP):
      self.CP, self.CP_SP = CP, CP_SP
      self.frame = 0
      self.button_frame = 0
      self.last_button_frame = 0

  base.IntelligentCruiseButtonManagementInterfaceBase = _Base
  sys.modules["opendbc.sunnypilot.car.intelligent_cruise_button_management_interface_base"] = base


_install_stubs()

import importlib.util  # noqa: E402

_spec = importlib.util.spec_from_file_location(
  "subaru_icbm", os.path.join(REPO, "opendbc_repo", "opendbc", "sunnypilot", "car", "subaru", "icbm.py"))
icbm = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(icbm)


class _CS:
  """Minimal CarState: engaged ACC and the relayed camera button.

  The set speed no longer comes from here -- it arrives on the ICBM struct in display units.
  """
  def __init__(self, set_mph=55, enabled=True, cruise_button=0):
    self.out = types.SimpleNamespace(cruiseState=types.SimpleNamespace(enabled=enabled))
    self.cruise_button = cruise_button


class _CCSP:
  """vTarget and vCruiseCluster are display units (mph here), whole numbers, never m/s."""
  def __init__(self, send, target_mph=55, cluster_mph=55):
    self.intelligentCruiseButtonManagement = types.SimpleNamespace(
      sendButton=send, vTarget=float(target_mph), vCruiseCluster=float(cluster_mph))


def _iface():
  return icbm.IntelligentCruiseButtonManagementInterface(CP=None, CP_SP=None)


def _settle(target_mph, start_mph, max_presses=40):
  """Drive the loop the way the car would: press, observe the snap, repeat.

  Returns (final set speed, number of presses). Loops far past any sane press count so an
  oscillation shows up as hitting the cap rather than hanging.
  """
  i = _iface()
  cluster = start_mph
  frame = 5_000
  presses = 0

  for _ in range(max_presses):
    send = (_SendButtonState.increase if target_mph > cluster
            else _SendButtonState.decrease if target_mph < cluster
            else _SendButtonState.none)
    btn = i.button_for(_CCSP(send, target_mph, cluster), _CS(cluster), frame)
    if btn == icbm.BUTTON_NONE:
      break

    # apply what the car would actually do with that button
    if btn == icbm.BUTTON_SET_COARSE:
      cluster = icbm.coarse_down(cluster)
    elif btn == icbm.BUTTON_RES_COARSE:
      cluster = icbm.coarse_up(cluster)
    elif btn == icbm.BUTTON_SET_FINE:
      cluster -= 1
    elif btn == icbm.BUTTON_RES_FINE:
      cluster += 1
    presses += 1
    frame += 200   # past the confirmation wait

  return cluster, presses


class TestSnapModel(unittest.TestCase):
  def test_snaps_to_multiple_of_five(self):
    self.assertEqual(icbm.coarse_down(63), 60)
    self.assertEqual(icbm.coarse_up(63), 65)
    self.assertEqual(icbm.coarse_down(58), 55)

  def test_on_a_multiple_it_steps_a_whole_five(self):
    self.assertEqual(icbm.coarse_down(60), 55)
    self.assertEqual(icbm.coarse_up(60), 65)


class TestNoOscillation(unittest.TestCase):
  """Regression for the hunting bug: 43 -> 55 used to cycle 53/58 forever."""

  def test_converges_from_below(self):
    final, presses = _settle(target_mph=55, start_mph=43)
    self.assertEqual(final, 55)
    self.assertLess(presses, 6)

  def test_converges_from_above(self):
    final, presses = _settle(target_mph=55, start_mph=72)
    self.assertEqual(final, 55)
    self.assertLess(presses, 6)

  def test_settles_and_stops_when_target_is_unreachable(self):
    """With coarse-only steps an odd target cannot be hit exactly; it must stop at the nearest
    reachable value rather than hunt around it."""
    final, presses = _settle(target_mph=58, start_mph=72)
    self.assertEqual(final, 60)          # 60 is 2 away; 55 would be 3
    self.assertLess(presses, 6)

  def test_already_on_target_sends_nothing(self):
    i = _iface()
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.increase, 55, 55), _CS(55), 5000),
                     icbm.BUTTON_NONE)

  def test_never_presses_away_from_target(self):
    """Even if the shared state machine asks for the wrong direction, decline it."""
    i = _iface()
    # sitting at 55 with target 55, but told to increase -- 60 is worse, so refuse
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.increase, 55, 55), _CS(55), 5000),
                     icbm.BUTTON_NONE)


class TestConfirmationWait(unittest.TestCase):
  def test_holds_off_until_the_set_speed_moves(self):
    i = _iface()
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72), 1000),
                     icbm.BUTTON_SET_COARSE)
    # cluster has not updated yet: no second press
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72), 1010),
                     icbm.BUTTON_NONE)
    # now it moves -- next press allowed
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.decrease, 55, 70), _CS(70), 1020),
                     icbm.BUTTON_SET_COARSE)

  def test_times_out_if_the_press_never_lands(self):
    i = _iface()
    i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72), 1000)
    stuck = 1000 + int(icbm.PRESS_CONFIRM_TIMEOUT / 0.01) + 1
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72), stuck),
                     icbm.BUTTON_SET_COARSE)


class TestGuards(unittest.TestCase):
  def test_never_presses_when_acc_disengaged(self):
    cs = _CS(72, enabled=False)
    self.assertEqual(i_btn := _iface().button_for(_CCSP(_SendButtonState.decrease, 55, 72), cs, 5000),
                     icbm.BUTTON_NONE, i_btn)

  def test_yields_while_driver_is_pressing(self):
    """Preglobal publishes no cruise buttonEvents, so the shared controller's driver check is
    dead here and this guard is the only thing keeping us off the bus."""
    cs = _CS(72, cruise_button=4)
    self.assertEqual(_iface().button_for(_CCSP(_SendButtonState.decrease, 55, 72), cs, 5000),
                     icbm.BUTTON_NONE)

  def test_cooldown_after_driver_releases(self):
    i = _iface()
    i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72, cruise_button=4), 5000)
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72), 5050),
                     icbm.BUTTON_NONE)
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72), 5000 + 101),
                     icbm.BUTTON_SET_COARSE)

  def test_no_target_sends_nothing(self):
    self.assertEqual(_iface().button_for(_CCSP(_SendButtonState.decrease, 0, 72), _CS(72), 5000),
                     icbm.BUTTON_NONE)

  def test_none_sends_nothing(self):
    self.assertEqual(_iface().button_for(_CCSP(_SendButtonState.none, 55, 72), _CS(72), 5000),
                     icbm.BUTTON_NONE)

  def test_declined_call_has_no_side_effect(self):
    i = _iface()
    i.button_for(_CCSP(_SendButtonState.none, 55, 72), _CS(72), 1000)
    self.assertEqual(i.button_for(_CCSP(_SendButtonState.decrease, 55, 72), _CS(72), 1001),
                     icbm.BUTTON_SET_COARSE)


class _Car:
  """Closed loop at the real 20 Hz: taps move the set speed after a delay, as logged on the car."""
  LAND_FRAMES = 15

  def __init__(self, cluster, target, engaged=True):
    self.i, self.cluster, self.target, self.engaged = _iface(), cluster, target, engaged
    self.frame, self.landing, self.icbm_presses = 5_000, [], 0

  def _tap(self, button):
    self.landing.append((self.frame + self.LAND_FRAMES, button))

  def run(self, seconds, driver=0):
    if driver:
      self._tap(driver)
    for _ in range(int(seconds * 20)):
      for due, button in [x for x in self.landing if x[0] <= self.frame]:
        self.landing.remove((due, button))
        self.cluster = icbm.coarse_down(self.cluster) if button == 2 else icbm.coarse_up(self.cluster)
      send = (_SendButtonState.none if not self.engaged or not self.target or self.target == self.cluster
              else _SendButtonState.increase if self.target > self.cluster else _SendButtonState.decrease)
      out = self.i.button_for(_CCSP(send, self.target, self.cluster), _CS(self.cluster, self.engaged, driver), self.frame)
      if out != icbm.BUTTON_NONE:
        self.icbm_presses += 1
        self._tap(out)
      self.frame += 5

  def driver_tap(self, button):
    self.run(0.15, driver=button)
    self.run(0.35)


class TestDriverHold(unittest.TestCase):
  """Slowing below the limit used to last about a second before ICBM pressed it back up."""

  def _slowed(self):
    car = _Car(cluster=75, target=74)
    car.run(2)
    for _ in range(3):
      car.driver_tap(icbm.BUTTON_SET_COARSE)
    self.assertEqual(car.cluster, 60)
    return car

  def test_a_lower_speed_the_driver_chose_sticks(self):
    car = self._slowed()
    car.run(60)
    self.assertEqual((car.cluster, car.icbm_presses), (60, 0))

  def test_a_higher_speed_the_driver_chose_sticks(self):
    car = _Car(cluster=65, target=65)
    car.driver_tap(icbm.BUTTON_RES_COARSE)
    car.run(60)
    self.assertEqual((car.cluster, car.icbm_presses), (70, 0))

  def test_a_new_limit_ends_the_hold(self):
    car = self._slowed()
    car.target = 51
    car.run(10)
    self.assertEqual(car.cluster, 50)

  def test_a_gap_in_the_limit_does_not_end_the_hold(self):
    car = self._slowed()
    car.target = 0
    car.run(5)
    car.target = 74
    car.run(30)
    self.assertEqual((car.cluster, car.icbm_presses), (60, 0))

  def test_the_hold_survives_braking_and_resuming(self):
    car = self._slowed()
    car.engaged = False
    car.run(5)
    car.run(0.1, driver=icbm.BUTTON_RES_COARSE)
    car.landing, car.cluster, car.engaged = [], 60, True
    car.run(30)
    self.assertEqual((car.cluster, car.icbm_presses), (60, 0))

  def test_engaging_is_not_an_override(self):
    """As logged on route 15e: the press starts disengaged, cruise engages mid-press, and the set
    speed appears about 0.2 s after that."""
    car = _Car(cluster=0, target=63, engaged=False)
    car.i.button_for(_CCSP(_SendButtonState.none, 63, 0), _CS(0, False, 4), car.frame - 5)
    car.engaged = True
    car.i.button_for(_CCSP(_SendButtonState.none, 63, 0), _CS(0, True, 4), car.frame)
    car.frame += 20
    car.cluster = 48
    car.run(10)
    self.assertEqual(car.cluster, 65)

  def test_a_press_that_changes_nothing_is_not_an_override(self):
    """RES also pulls away from a stop, leaving the set speed alone."""
    car = _Car(cluster=45, target=55)
    for _ in range(3):
      car.i.button_for(_CCSP(_SendButtonState.increase, 55, 45), _CS(45, True, 4), car.frame)
      car.frame += 5
    car.run(10)
    self.assertEqual(car.cluster, 55)


class TestCurves(unittest.TestCase):
  """The shared controller lowers the target for a curve and marks it, so it does not count as a new limit."""

  def test_slows_and_comes_back(self):
    car = _Car(cluster=65, target=63)
    car.run(5)
    car.target = 55 + icbm.CURVE_MARK
    car.run(5)
    self.assertEqual((car.cluster, car.icbm_presses), (55, 2))
    car.target = 63
    car.run(5)
    self.assertEqual((car.cluster, car.icbm_presses), (65, 4))

  def test_a_speed_the_driver_chose_is_left_alone(self):
    car = _Car(cluster=65, target=63)
    car.run(2)
    car.driver_tap(icbm.BUTTON_RES_COARSE)
    for target in (55 + icbm.CURVE_MARK, 63):
      car.target = target
      car.run(20)
      self.assertEqual((car.cluster, car.icbm_presses), (70, 0))

  def test_speeding_back_up_in_a_curve_is_the_drivers_call(self):
    car = _Car(cluster=65, target=63)
    car.run(2)
    car.target = 60 + icbm.CURVE_MARK
    car.run(3)
    self.assertEqual(car.cluster, 60)
    car.driver_tap(icbm.BUTTON_RES_COARSE)
    car.run(20)
    self.assertEqual((car.cluster, car.icbm_presses), (65, 1))

  def test_a_new_limit_during_a_curve_still_ends_the_hold(self):
    car = _Car(cluster=65, target=63)
    car.run(2)
    car.driver_tap(icbm.BUTTON_RES_COARSE)
    car.target = 45 + icbm.CURVE_MARK
    car.run(5)
    car.target = 51
    car.run(10)
    self.assertEqual(car.cluster, 50)


class TestFineStep(unittest.TestCase):
  def test_disabled_by_default(self):
    """Coarse-only until the probe confirms a single frame of code 3/5 does the 1 mph action."""
    self.assertFalse(icbm.FINE_STEP_ENABLED)

  def test_fine_lands_exactly_when_enabled(self):
    icbm.FINE_STEP_ENABLED = True
    try:
      final, presses = _settle(target_mph=58, start_mph=72)
      self.assertEqual(final, 58)
      self.assertLess(presses, 8)
    finally:
      icbm.FINE_STEP_ENABLED = False


class TestNotAllowed(unittest.TestCase):
  def test_no_press_but_the_drivers_press_still_counts(self):
    i = _iface()
    up = _CCSP(_SendButtonState.increase, target_mph=55, cluster_mph=40)
    self.assertEqual(icbm.BUTTON_NONE, i.button_for(up, _CS(), 5_000, allowed=False))
    i.button_for(up, _CS(cruise_button=4), 5_005, allowed=False)
    i.button_for(_CCSP(_SendButtonState.increase, target_mph=55, cluster_mph=45), _CS(), 5_010, allowed=False)
    self.assertTrue(i.driver_hold)
    self.assertEqual(icbm.BUTTON_NONE, i.button_for(_CCSP(_SendButtonState.increase, target_mph=55, cluster_mph=45), _CS(), 6_000))


if __name__ == "__main__":
  unittest.main(verbosity=2)
