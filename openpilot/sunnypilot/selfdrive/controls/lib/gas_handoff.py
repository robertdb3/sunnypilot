"""
Brings the brakes back gradually after the driver lets go of the gas.

With openpilot longitudinal, touching the gas drops openpilot's brake to nothing, and letting go used to bring the
planner's whole request back within 0.3 s. A driver easing the car toward a stop it brakes too early for felt that
as a lurch at every tap.

While the gas is pressed, and for a moment after, this limits how hard the planner may ask to slow down. It never
asks for more than the planner did, and it steps aside at once when braking can't wait: a hard request, or a car
ahead that is near or closing. No openpilot imports: the fork's build tests this file on plain python.
"""

START_ACCEL = -0.2       # m/s^2 allowed the moment the gas is released, less than the closed throttle gives
RATE = 0.7               # m/s^3 the limit moves after that
MAX_TIME = 1.5           # s, a stronger request comes back faster so that it is in full by then

# Anything past these brakes in full immediately
HARD_ACCEL = -2.0        # m/s^2 requested
MIN_HEADWAY = 1.0        # s to the car ahead
MAX_LEAD_DECEL = 1.0     # m/s^2 needed to match the speed of the car ahead before reaching it
LEAD_MARGIN = 4.0        # m left behind it


def lead_needs_brakes(v_ego: float, distance: float, v_lead: float) -> bool:
  gap = max(distance - LEAD_MARGIN, 0.1)
  closing = max(v_ego - v_lead, 0.0)
  return distance < v_ego * MIN_HEADWAY or closing ** 2 / (2 * gap) > MAX_LEAD_DECEL


class GasHandoff:
  def __init__(self, dt: float):
    self.dt = dt
    self.limit: float | None = None      # None: not limiting

  def update(self, gas_pressed: bool, accel: float, v_ego: float, leads: list[tuple[float, float]]) -> float:
    """The planner's accel, limited. leads: (distance, speed) of each car ahead"""
    if gas_pressed:
      self.limit = START_ACCEL
    elif self.limit is not None:
      self.limit -= max(RATE, (START_ACCEL - accel) / MAX_TIME) * self.dt
      if accel >= self.limit:
        self.limit = None                # caught up, the next request is a new one

    if self.limit is None:
      return accel
    if accel <= HARD_ACCEL or any(lead_needs_brakes(v_ego, *lead) for lead in leads):
      if not gas_pressed:
        self.limit = None                # stay out of it until the gas is pressed again
      return accel
    return max(accel, self.limit)
