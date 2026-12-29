"""Messages that show up on a dimmed screen without brightening it."""

# Silent and routine: the driver's own blinker causes them. Blindspot and road edge warnings are not here
QUIET_EVENTS = frozenset({"preLaneChangeLeft", "preLaneChangeRight", "laneChange", "laneTurnLeft", "laneTurnRight"})


def is_quiet(alert_type: str) -> bool:
  """alert_type is the event's name and type, like preLaneChangeLeft/warning."""
  return alert_type.split("/")[0] in QUIET_EVENTS
