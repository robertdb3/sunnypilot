"""Tests for the blinker messages that leave a dimmed screen dim (patch 0026).

    python3 tests/test_quiet_alerts.py

A renamed event would quietly bring the bright screen back, and one that upstream turns into a warning must
brighten it again, so both are checked against the event tables.
"""
import ast
import importlib.util
import os
import unittest

ROOT = os.path.join(os.path.dirname(__file__), "..", "sunnypilot", "openpilot")
spec = importlib.util.spec_from_file_location("quiet_alerts", os.path.join(ROOT, "selfdrive", "ui", "sunnypilot", "quiet_alerts.py"))
quiet_alerts = importlib.util.module_from_spec(spec)
spec.loader.exec_module(quiet_alerts)


def alerts() -> dict[str, list[str]]:
  """Every event's alerts, as source, from both event tables."""
  found: dict[str, list[str]] = {}
  for path in ("selfdrive/selfdrived/events.py", "sunnypilot/selfdrive/selfdrived/events.py"):
    with open(os.path.join(ROOT, path)) as f:
      tree = ast.parse(f.read())
    for table in (n for n in ast.walk(tree) if isinstance(n, ast.Dict)):
      for key, val in zip(table.keys, table.values, strict=True):
        if isinstance(key, ast.Attribute) and ast.unparse(key.value) in ("EventName", "EventNameSP") and isinstance(val, ast.Dict):
          found.setdefault(key.attr, []).extend(ast.unparse(v) for v in val.values)
  return found


class TestQuietAlerts(unittest.TestCase):
  def test_quiet_events_are_silent_and_routine(self):
    table = alerts()
    for event in quiet_alerts.QUIET_EVENTS - {"laneChangeRoadEdge"}:
      self.assertTrue(table.get(event), event)
      for alert in table[event]:
        self.assertIn("AlertStatus.normal", alert, event)
        self.assertIn("AudibleAlert.none", alert, event)

  def test_road_edge_is_quiet_and_low_priority(self):
    # it chimes, so the driver still hears it; anything more urgent than that must brighten the screen again
    self.assertTrue(quiet_alerts.is_quiet("laneChangeRoadEdge/warning"))
    table = alerts()["laneChangeRoadEdge"]
    self.assertTrue(table)
    for alert in table:
      self.assertIn("AlertStatus.userPrompt", alert)
      self.assertIn("Priority.LOW", alert)

  def test_warnings_still_brighten(self):
    table = alerts()
    for event in ("laneChangeBlocked", "steerSaturated"):
      self.assertIn(event, table)
      self.assertFalse(quiet_alerts.is_quiet(f"{event}/warning"))
    self.assertFalse(quiet_alerts.is_quiet(""))
    self.assertTrue(quiet_alerts.is_quiet("preLaneChangeLeft/warning"))


if __name__ == "__main__":
  unittest.main(verbosity=2)
