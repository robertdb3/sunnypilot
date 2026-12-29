"""Tests for the home screen's ICBM / Alpha switch (patch 0025).

    python3 tests/test_cruise_mode.py

The settings refresh below copies the rules in ui_state.update_params that delete settings, because that is what
the switch has to work around.
"""
import importlib.util
import os
import unittest
from types import SimpleNamespace

PATH = os.path.join(os.path.dirname(__file__), "..", "sunnypilot", "openpilot", "selfdrive", "ui", "sunnypilot", "cruise_mode.py")
spec = importlib.util.spec_from_file_location("cruise_mode", PATH)
cruise_mode = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cruise_mode)
CruiseMode = cruise_mode.CruiseMode

ALPHA, ICBM, SCC = "AlphaLongitudinalEnabled", "IntelligentCruiseButtonManagement", "SmartCruiseControlVision"


class Params:
  def __init__(self, *on):
    self.on = set(on)

  def get_bool(self, key):
    return key in self.on

  def put_bool(self, key, val, block=False):
    (self.on.add if val else self.on.discard)(key)


class UiState:
  def __init__(self, *on, available=True, offroad=True):
    self.params = Params(*on)
    self.CP = SimpleNamespace(alphaLongitudinalAvailable=available)
    self.offroad = offroad

  def is_offroad(self):
    return self.offroad

  def update_params(self):
    on = self.params.on
    if not self.CP.alphaLongitudinalAvailable:
      on.discard(ALPHA)
    if ALPHA in on:
      on.discard(ICBM)
    if not on & {ALPHA, ICBM}:
      on.discard(SCC)


class TestCruiseMode(unittest.TestCase):
  def test_shows_what_the_next_drive_uses(self):
    for on, mode in (((ICBM,), CruiseMode.ICBM), ((ALPHA,), CruiseMode.ALPHA), ((ALPHA, ICBM), CruiseMode.ALPHA), ((), CruiseMode.STOCK)):
      self.assertEqual(mode, cruise_mode.get_mode(Params(*on)))

  def test_there_and_back_keeps_icbm_and_smart_cruise(self):
    ui = UiState(ICBM, SCC)
    self.assertTrue(cruise_mode.set_mode(ui, CruiseMode.ALPHA))
    self.assertEqual({ALPHA, SCC}, ui.params.on)
    self.assertTrue(cruise_mode.set_mode(ui, CruiseMode.ICBM))
    self.assertEqual({ICBM, SCC}, ui.params.on)

  def test_alpha_needs_a_car_that_offers_it(self):
    for ui in (UiState(ICBM, available=False), UiState(ICBM)):
      if ui.CP.alphaLongitudinalAvailable:
        ui.CP = None
      self.assertFalse(cruise_mode.set_mode(ui, CruiseMode.ALPHA))
      self.assertEqual({ICBM}, ui.params.on)

  def test_no_switching_while_driving(self):
    for on, mode in ((ICBM, CruiseMode.ALPHA), (ALPHA, CruiseMode.ICBM)):
      ui = UiState(on, offroad=False)
      self.assertFalse(cruise_mode.set_mode(ui, mode))
      self.assertEqual({on}, ui.params.on)


if __name__ == "__main__":
  unittest.main()
