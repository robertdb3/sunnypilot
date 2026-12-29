"""Which cruise the next drive uses: EyeSight's with ICBM, or openpilot's gas and brake (Alpha)."""
from enum import Enum


class CruiseMode(Enum):
  ICBM = "icbm"
  ALPHA = "alpha"
  STOCK = "stock"  # neither: EyeSight's cruise, and nothing presses the buttons


def get_mode(params) -> CruiseMode:
  if params.get_bool("AlphaLongitudinalEnabled"):
    return CruiseMode.ALPHA
  return CruiseMode.ICBM if params.get_bool("IntelligentCruiseButtonManagement") else CruiseMode.STOCK


def alpha_available(ui_state) -> bool:
  """From the car's last start. False after switching from a build without it, until the car has been started once."""
  return ui_state.CP is not None and ui_state.CP.alphaLongitudinalAvailable


def set_mode(ui_state, mode: CruiseMode) -> bool:
  """Switch between ICBM and ALPHA. Only while parked, because the car reads it when it starts."""
  if not ui_state.is_offroad() or (mode == CruiseMode.ALPHA and not alpha_available(ui_state)):
    return False

  params = ui_state.params
  if mode == CruiseMode.ALPHA:
    params.put_bool("AlphaLongitudinalEnabled", True, block=True)
  else:
    # Both are written before the refresh below. With neither on, it would also clear the settings that depend
    # on one of them, like the Smart Cruise Control toggles
    params.put_bool("AlphaLongitudinalEnabled", False, block=True)
    params.put_bool("IntelligentCruiseButtonManagement", True, block=True)
  ui_state.update_params()
  return get_mode(params) == mode
