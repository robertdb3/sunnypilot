#!/usr/bin/env python3
"""Custom UI code must draw through the same raylib binding as upstream's UI.

    SUNNYPILOT=<built tree> python tests/test_ui_raylib_binding.py

sunnypilot moved the device UI to raylib_nb, a software-rendered build with no 3D API. pyray is still
installed, but it is a separate, statically linked raylib whose window is never opened, so a patch
that keeps `import pyray` applies cleanly and only breaks on the device. This catches that at build time.
"""
import ast
import os
import unittest
from pathlib import Path

ROOT = Path(os.environ.get("SUNNYPILOT", Path(__file__).resolve().parent.parent / "sunnypilot")) / "openpilot"
UI_DIRS = ("selfdrive/ui", "system/ui")


def imported_modules(path: Path) -> set[str]:
  names = set()
  for node in ast.walk(ast.parse(path.read_text(), str(path))):
    if isinstance(node, ast.Import):
      names.update(alias.name.split(".")[0] for alias in node.names)
    elif isinstance(node, ast.ImportFrom) and node.module and node.level == 0:
      names.add(node.module.split(".")[0])
  return names


class TestUiRaylibBinding(unittest.TestCase):
  def ui_files(self):
    files = [p for d in UI_DIRS for p in (ROOT / d).rglob("*.py")]
    self.assertTrue(files, f"no UI sources under {ROOT}")
    return files

  def test_upstream_ui_uses_raylib_nb(self):
    # if upstream ever moves again, this fails first and says why the next test matters
    users = [p for p in self.ui_files() if "raylib_nb" in imported_modules(p)]
    self.assertGreater(len(users), 10)

  def test_no_ui_file_imports_pyray(self):
    offenders = sorted(str(p.relative_to(ROOT)) for p in self.ui_files() if "pyray" in imported_modules(p))
    self.assertEqual(offenders, [], "these draw into a raylib whose window is never opened")

  def test_custom_ui_files_use_raylib_nb(self):
    for rel in ("selfdrive/ui/sunnypilot/onroad/map_panel.py", "selfdrive/ui/sunnypilot/onroad/reckless_border.py",
                "selfdrive/ui/sunnypilot/onroad/edge_signals.py", "selfdrive/ui/sunnypilot/layouts/home.py",
                "selfdrive/ui/sunnypilot/layouts/cruise_mode_card.py"):
      self.assertIn("raylib_nb", imported_modules(ROOT / rel), rel)


if __name__ == "__main__":
  unittest.main(verbosity=2)
