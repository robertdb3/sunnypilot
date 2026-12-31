"""Messages that show up on a dimmed screen without brightening it."""

# Routine: the driver's own blinker causes them, and a road edge is plain to see. Blindspot warnings are not here
QUIET_EVENTS = frozenset({"preLaneChangeLeft", "preLaneChangeRight", "laneChange", "laneChangeRoadEdge", "laneTurnLeft", "laneTurnRight"})


def is_quiet(alert_type: str) -> bool:
  """alert_type is the event's name and type, like preLaneChangeLeft/warning."""
  return alert_type.split("/")[0] in QUIET_EVENTS
