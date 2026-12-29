"""
What the onroad screen shows as the cruise set speed when the car, not openpilot, owns it.

Preglobal Subarus publish no cruise button events. openpilot normally follows those to keep its own copy
of the set speed (carState.vCruiseCluster), so with the button manager on, that copy freezes the moment
cruise engages: at "unset" (255) the first time, or at whatever the set speed was before. Everything drawn
from it is then wrong, including the arrow that compares it with the speed limit.

The dash reports the real set speed on every frame, so use that. No raylib and no ui_state in here: the
fork's build tests this file without a screen.
"""
SET_SPEED_NA = 255
MS_TO_KPH = 3.6

HOLD_TIME = 1.5     # s the arrow stays after the set speed last moved
REQUEST_TIME = 1.0  # s a button request still explains a set speed change, which reaches the dash later


def car_owns_set_speed(CP, CP_SP) -> bool:
  """True when the car keeps the set speed and openpilot can't see the presses that change it"""
  if CP is None or CP_SP is None:
    return False
  return CP.brand == "subaru" and CP.pcmCruise and not CP_SP.pcmCruiseSpeed


def set_speed_kph(CS, CP, CP_SP) -> float:
  """The set speed to display. SET_SPEED_NA when there is none"""
  if not car_owns_set_speed(CP, CP_SP):
    return CS.vCruiseCluster
  speed = CS.cruiseState.speedCluster if CS.cruiseState.available else 0.0
  return speed * MS_TO_KPH if speed > 0 else SET_SPEED_NA


class SetSpeedMotion:
  """Which way the button manager is moving the set speed: 1 up, -1 down, 0 not moving.

  Taken from the moves themselves, not from the request. The request can stay on for as long as the set
  speed is off target, e.g. at 65 with a 63 target, which 5 mph steps can never land on.
  """

  def __init__(self):
    self._reset()

  def _reset(self) -> None:
    self._last_speed: int | None = None
    self._requested_at = {1: -1e9, -1: -1e9}
    self._moved_at = -1e9
    self._direction = 0

  def update(self, enabled: bool, set_speed: int, requested: int, now: float) -> int:
    if not enabled or set_speed <= 0:
      self._reset()
      return 0

    if requested:
      self._requested_at[requested] = now

    if self._last_speed is not None and set_speed != self._last_speed:
      direction = 1 if set_speed > self._last_speed else -1
      if now - self._requested_at[direction] <= REQUEST_TIME:
        self._direction, self._moved_at = direction, now
      else:
        self._direction = 0  # the driver's own press: nothing to announce
    self._last_speed = set_speed

    if now - self._moved_at > HOLD_TIME:
      self._direction = 0
    return self._direction
