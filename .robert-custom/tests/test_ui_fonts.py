"""Tests for the UI fonts (patch 0028).

    python3 tests/test_ui_fonts.py

raylib falls back to a tiny bitmap font without an error when a file is missing or is not a font (an LFS pointer,
for example), so check that every file the UI names is a real one with the characters the driving screen needs.
"""
import ast
import os
import struct
import unittest

ROOT = os.path.join(os.path.dirname(__file__), "..", "sunnypilot", "openpilot")
FONTS = os.path.join(ROOT, "selfdrive", "assets", "fonts")


def tables(data: bytes) -> dict[str, bytes]:
  found = {}
  for i in range(struct.unpack(">H", data[4:6])[0]):
    tag, _, offset, length = struct.unpack(">4sLLL", data[12 + 16 * i:28 + 16 * i])
    found[tag.decode()] = data[offset:offset + length]
  return found


def glyph_ids(cmap: bytes) -> dict[int, int]:
  """Characters to glyphs, from the format 4 table every font here has."""
  for i in range(struct.unpack(">H", cmap[2:4])[0]):
    offset = struct.unpack(">L", cmap[8 + 8 * i:12 + 8 * i])[0]
    sub = cmap[offset:]
    if struct.unpack(">H", sub[:2])[0] != 4:
      continue
    n = struct.unpack(">H", sub[6:8])[0] // 2
    end, start, delta, rng = (struct.unpack(f">{n}H", sub[a:a + 2 * n]) for a in (14, 16 + 2 * n, 16 + 4 * n, 16 + 6 * n))
    ids = {}
    for k in range(n):
      for c in range(start[k], min(end[k], 0xFFFE) + 1):
        at = 16 + 6 * n + 2 * k + rng[k] + 2 * (c - start[k])
        gid = struct.unpack(">H", sub[at:at + 2])[0] if rng[k] else c
        if gid:
          ids[c] = (gid + delta[k]) & 0xFFFF
    return ids
  return {}


def advance(font: dict[str, bytes], gid: int) -> int:
  n = struct.unpack(">H", font["hhea"][34:36])[0]
  return struct.unpack(">H", font["hmtx"][4 * min(gid, n - 1):4 * min(gid, n - 1) + 2])[0]


def named_fonts() -> set[str]:
  with open(os.path.join(ROOT, "system", "ui", "lib", "application.py")) as f:
    weights = next(n for n in ast.parse(f.read()).body if isinstance(n, ast.ClassDef) and n.name == "FontWeight")
  return {n.value for n in ast.walk(weights) if isinstance(n, ast.Constant) and str(n.value).endswith((".ttf", ".otf"))}


class TestUiFonts(unittest.TestCase):
  def test_every_named_font_is_a_real_font(self):
    self.assertIn("Signs-Bold.ttf", named_fonts())
    self.assertIn("Text-Regular.ttf", named_fonts())
    for name in named_fonts():
      with open(os.path.join(FONTS, name), "rb") as f:
        self.assertIn(f.read(4), (b"\x00\x01\x00\x00", b"OTTO", b"true"), name)

  def test_our_fonts_cover_the_ui_and_keep_digits_one_width(self):
    needed = set(range(32, 127)) | set(map(ord, "–×°§•→←↑↓€£¥"))
    for name in ("Signs-Bold", "Signs-SemiBold", "Text-Medium", "Text-Regular"):
      with open(os.path.join(FONTS, name + ".ttf"), "rb") as f:
        font = tables(f.read())
      ids = glyph_ids(font["cmap"])
      self.assertFalse({chr(c) for c in needed - set(ids)}, name)
      self.assertEqual(len({advance(font, ids[ord(d)]) for d in "0123456789"}), 1, name)

  def test_layout_metrics_match_inter(self):
    """Same line box shape as Inter, so text sits where it did."""
    for name in ("Signs-Bold", "Signs-SemiBold", "Text-Medium", "Text-Regular"):
      ratio = []
      for file in (name, "Inter-" + name.split("-")[1]):
        with open(os.path.join(FONTS, file + ".ttf"), "rb") as f:
          ascent, descent, gap = struct.unpack(">hhh", tables(f.read())["hhea"][4:10])
        ratio.append(ascent / (ascent - descent))
      self.assertAlmostEqual(*ratio, places=2, msg=name)


if __name__ == "__main__":
  unittest.main()
