"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import raylib_nb as rl

from openpilot.cereal import log
from openpilot.selfdrive.ui.sunnypilot.onroad.developer_ui import get_bottom_dev_ui_offset
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget

FONT_SIZE = 44
PILL_HEIGHT = 64
PILL_PADDING = 70
BOTTOM_MARGIN = 28
TORQUE_BAR_HEIGHT = 110
MAX_WIDTH = 0.45  # of the screen: clear of the driver monitoring icon and the map panel


class RoadNameRenderer(Widget):
  def __init__(self):
    super().__init__()
    self.road_name = ""
    self.is_metric = False
    self.font_demi = gui_app.font(FontWeight.SEMI_BOLD)

  def update(self):
    sm = ui_state.sm
    if not ui_state.received_since_started("carState"):
      return

    self.is_metric = ui_state.is_metric

    if sm.updated["liveMapDataSP"]:
      lmd = sm["liveMapDataSP"]
      self.road_name = lmd.roadName

  def _render(self, rect: rl.Rectangle):
    if not self.road_name or not ui_state.road_name_toggle:
      return
    if ui_state.sm['selfdriveState'].alertSize != log.SelfdriveState.AlertSize.none:
      return  # alerts use this space

    text = self.road_name
    size = measure_text_cached(self.font_demi, text, FONT_SIZE)
    max_text_width = rect.width * MAX_WIDTH - PILL_PADDING
    while size.x > max_text_width and len(text) > 4:
      text = text.removesuffix("...")[:-1].rstrip() + "..."
      size = measure_text_cached(self.font_demi, text, FONT_SIZE)

    width = size.x + PILL_PADDING
    bottom = rect.y + rect.height - BOTTOM_MARGIN - get_bottom_dev_ui_offset() - (TORQUE_BAR_HEIGHT if ui_state.torque_bar else 0)
    pill = rl.Rectangle(rect.x + rect.width / 2 - width / 2, bottom - PILL_HEIGHT, width, PILL_HEIGHT)
    rl.draw_rectangle_rounded(pill, 1.0, 10, rl.Color(0, 0, 0, 150))

    origin = rl.Vector2(pill.x + pill.width / 2 - size.x / 2, pill.y + pill.height / 2 - size.y / 2)
    rl.draw_text_ex(self.font_demi, text, origin, FONT_SIZE, 0, rl.Color(255, 255, 255, 225))
