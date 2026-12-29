"""
Lowers the button manager's target before a curve that is too sharp for the current speed, and puts it back after.

Meant for cars where openpilot only moves the stock cruise set speed, in steps of 5. It uses the lateral
acceleration that Smart Cruise Control - Vision predicts, and that toggle turns it on.

It only ever lowers the target below the speed limit, never by more than MAX_DROP, and the car still picks its own
braking. It softens a curve. It does not guarantee the car can hold one.

Speeds here are whole display units (mph or kph), like the set speed. No openpilot imports: the fork's build tests
this file on plain python.
"""
import math

STEP = 5                 # the set speed moves in multiples of this
MAX_LAT_ACCEL = 2.2      # m/s^2 to aim for. Steering ran out at about 2.6 on this car
MAX_DROP = 10            # never go further than this below the speed ICBM would otherwise settle on
MIN_SPEED = {False: 45, True: 70}   # below this, predictions are mostly junctions and turns

# This car's vEgo reads 5% above GPS at every speed, and it settles 4-5% above the cruise set speed.
# The prediction is in vEgo terms, so convert before comparing it with a set speed.
SPEED_OVER_SET = 1.05

CONFIRM_TIME = 0.3       # s the prediction has to call for a lower speed
RELEASE_TIME = 7.0       # s the road ahead has to stay clear before speeding up again: curves come in groups
RELEASE_MARGIN = 5       # ...and by how much it has to be clear

# Added to the published target so the car port can tell a curve from a new speed limit: a new limit ends a
# driver's own set speed, a curve must not. The structs are prebuilt, so there is no field for it. The port rounds
# this away, and a quarter is exact in Float32.
CURVE_MARK = 0.25


def nearest_step(speed: float) -> int:
  return int(math.floor(speed / STEP + 0.5) * STEP)


class CurveSlowdown:
  def __init__(self, dt: float):
    self.dt = dt
    self.reset()

  def reset(self) -> None:
    self.target: int | None = None
    self._pending: int | None = None
    self._confirm = 0.0
    self._clear = 0.0

  def update(self, enabled: bool, limit: int, v_ego: float, predicted_lat_accel: float, is_metric: bool) -> int | None:
    """The lowered target, or None when there is no curve to slow for"""
    if not enabled or limit <= 0 or not math.isfinite(predicted_lat_accel) or not math.isfinite(v_ego):
      self.reset()
      return None

    base = nearest_step(limit)
    if self.target is None and v_ego < MIN_SPEED[is_metric]:
      self._pending, self._confirm = None, 0.0
      return None

    curve_speed = v_ego * math.sqrt(MAX_LAT_ACCEL / max(predicted_lat_accel, 0.05)) / SPEED_OVER_SET
    wanted = max(int(curve_speed // STEP) * STEP, base - MAX_DROP)

    # lower, once the prediction has asked for it long enough. The mildest request in that time counts
    if wanted < (base if self.target is None else self.target):
      self._pending = wanted if self._pending is None else max(self._pending, wanted)
      self._confirm += self.dt
      if self._confirm >= CONFIRM_TIME:
        self.target = self._pending
        self._pending, self._confirm = None, 0.0
    else:
      self._pending, self._confirm = None, 0.0

    # restore in one go, once the road ahead has been clear for a while
    if self.target is not None:
      self._clear = self._clear + self.dt if curve_speed >= base + RELEASE_MARGIN else 0.0
      if self._clear >= RELEASE_TIME or self.target >= base:
        self.reset()
    return self.target
