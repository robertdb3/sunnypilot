#!/usr/bin/env python3
"""Build the UI fonts of patch 0028 from Overpass and IBM Plex Sans.

    build_fonts.py <raw fonts dir> <openpilot/selfdrive/assets/fonts>    (needs fonttools)

The raw dir holds the variable fonts from github.com/google/fonts, ofl/overpass and ofl/ibmplexsans, saved as
overpass.ttf and plex.ttf. Each result is a drop-in for the Inter file it replaces: same cap height and baseline,
so no layout moves, digits of one width, and Inter's glyph for any character the font lacks. They are renamed
because "Plex" is a Reserved Font Name.
"""
import io
import sys
from pathlib import Path

from fontTools import subset
from fontTools.pens.boundsPen import BoundsPen
from fontTools.pens.recordingPen import DecomposingRecordingPen
from fontTools.pens.transformPen import TransformPen
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

FONTS = (("overpass", "Signs", "Bold", 700), ("overpass", "Signs", "SemiBold", 600),
         ("plex", "Text", "Medium", 500), ("plex", "Text", "Regular", 400))
# Latin, Greek, Cyrillic, Vietnamese, then punctuation, currency, arrows and shapes
BLOCKS = ((0x20, 0x250), (0x2B0, 0x530), (0x1E00, 0x1F00), (0x2000, 0x2C00))


def cap_height(font: TTFont) -> float:
  glyphs = font.getGlyphSet()
  pen = BoundsPen(glyphs)
  glyphs[font.getBestCmap()[ord("H")]].draw(pen)
  return pen.bounds[3]


def tabular(font: TTFont) -> dict[str, str]:
  gsub = font["GSUB"].table
  found: dict[str, str] = {}
  for record in gsub.FeatureList.FeatureRecord:
    if record.FeatureTag == "tnum":
      for index in record.Feature.LookupListIndex:
        for table in gsub.LookupList.Lookup[index].SubTable:
          found.update(getattr(getattr(table, "ExtSubTable", table), "mapping", {}))
  return found


def build(raw: Path, assets: Path, source: str, name: str, style: str, weight: int) -> None:
  inter = TTFont(assets / f"Inter-{style}.ttf")
  font = TTFont(raw / f"{source}.ttf", recalcTimestamp=False)
  axes = {a.axisTag: a.defaultValue for a in font["fvar"].axes} | {"wght": weight}
  font = instantiateVariableFont(font, axes)
  scale = cap_height(font) / cap_height(inter)
  cmap, digits = font.getBestCmap(), tabular(font)
  remap = {c: digits.get(cmap[c], cmap[c]) for c in range(0x30, 0x3A)}

  glyphs, wanted = inter.getGlyphSet(), [c for c in inter.getBestCmap() if any(a <= c < b for a, b in BLOCKS)]
  for c in wanted:
    if c not in cmap:
      glyph = glyphs[inter.getBestCmap()[c]]
      outline, pen = DecomposingRecordingPen(glyphs), TTGlyphPen(None)
      glyph.draw(outline)
      outline.replay(TransformPen(pen, (scale, 0, 0, scale, 0, 0)))
      remap[c] = f"inter.{c:05X}"
      font["glyf"][remap[c]], font["hmtx"][remap[c]] = pen.glyph(), (round(glyph.width * scale), 0)
  for table in font["cmap"].tables:
    if table.isUnicode() and table.format != 14:
      table.cmap.update({c: g for c, g in remap.items() if table.format != 4 or c <= 0xFFFF})

  head, ref = font["hhea"], inter["hhea"]
  head.ascent = round(ref.ascent * scale)
  head.descent = head.ascent - round((ref.ascent - ref.descent) * scale)
  head.lineGap = 0
  family = f"Custompilot {name}"
  for number, text in ((1, f"{family} {style}"), (2, "Regular"), (3, f"{family} {style}"), (4, f"{family} {style}"),
                       (6, f"Custompilot{name}-{style}"), (16, family), (17, style)):
    font["name"].setName(text, number, 3, 1, 0x409)

  buffer = io.BytesIO()                      # the subsetter needs a font that knows its new glyphs
  font.save(buffer)
  font = TTFont(buffer, recalcTimestamp=False)
  options = subset.Options(layout_features=[], name_IDs=[0, 1, 2, 3, 4, 6, 7, 13, 14, 16, 17], notdef_outline=True, hinting=False,
                           drop_tables=["GSUB", "GPOS", "GDEF", "STAT", "DSIG"])
  subsetter = subset.Subsetter(options)
  subsetter.populate(unicodes=wanted)
  subsetter.subset(font)
  font.save(assets / f"{name}-{style}.ttf")


if __name__ == "__main__":
  for args in FONTS:
    build(Path(sys.argv[1]), Path(sys.argv[2]), *args)
