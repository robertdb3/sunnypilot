"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import time
import raylib_nb as rl
from openpilot.common.constants import CV
from openpilot.selfdrive.ui.layouts.home import HomeLayout, HomeLayoutState, HEAD_BUTTON_FONT_SIZE, REFRESH_INTERVAL, SPACING
from openpilot.selfdrive.ui.sunnypilot.layouts.cruise_mode_card import CruiseModeCard
from openpilot.selfdrive.ui.sunnypilot.layouts.settings.trips import TripsLayout
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app, FontWeight, TextAlignment
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.lib.multilang import tr, trn
from openpilot.system.ui.widgets.label import gui_label

BRAND_FONT_SIZE = 48
BRAND_DESC_SPACING = 12
CRUISE_MODE_HEIGHT = 190
COMPACT_CARD_HEIGHT = 400  # below this a trips card has no room for its icons


class HomeTrips(TripsLayout):
  """The Trips panel for the home screen. The one in settings downloads the totals, this one only reads them."""

  def __init__(self):
    super().__init__()
    self._last_read = time.monotonic()

  def _update_loop(self):
    pass

  def _render(self, rect: rl.Rectangle):
    if time.monotonic() - self._last_read >= REFRESH_INTERVAL:
      self._stats = self._get_stats()
      self._last_read = time.monotonic()
    super()._render(rect)

  def _render_stat_group(self, x, y, width, height, title, data, is_metric):
    # The settings panel's layout is taller than these cards, so its labels would touch the bottom edge
    rl.draw_rectangle_rounded(rl.Rectangle(x, y, width, height), 0.05, 10, rl.Color(30, 30, 30, 255))
    gui_label(rl.Rectangle(x + 50, y + 28, width - 100, 50), title, 44, rl.Color(200, 200, 200, 255), font_weight=FontWeight.BOLD)

    distance = data.get("distance", 0) * (CV.MPH_TO_KPH if is_metric else 1)
    columns = ((self._icon_drives, int(data.get("routes", 0)), tr("Drives")),
               (self._icon_distance, int(distance), tr("KM") if is_metric else tr("Miles")),
               (self._icon_hours, int(data.get("minutes", 0) / 60), tr("Hours")))
    col_width = width / len(columns)
    compact = height < COMPACT_CARD_HEIGHT
    top = y + (height - 160) / 2 - 60 if compact else y + (height - 250) / 2 + 25
    for i, (icon, value, unit) in enumerate(columns):
      col_x = x + i * col_width
      if not compact:
        rl.draw_texture_ex(icon, rl.Vector2(int(col_x + (col_width - icon.width) / 2), int(top + (80 - icon.height) / 2)), 0.0, 1.0, rl.WHITE)
      gui_label(rl.Rectangle(col_x, top + 90, col_width, 105), f"{value:,}", 100, font_weight=FontWeight.BOLD, alignment=TextAlignment.CENTER)
      gui_label(rl.Rectangle(col_x, top + 200, col_width, 50), unit, 44, rl.Color(160, 160, 160, 255), alignment=TextAlignment.CENTER)
    return y + height


class HomeLayoutSP(HomeLayout):
  def __init__(self):
    super().__init__()
    self._trips = HomeTrips()
    self._cruise_mode = CruiseModeCard()

  def _render_home_content(self):
    # trips instead of the comma prime and Firehose panels. An unpaired device still needs the pairing button
    if ui_state.prime_state.is_paired():
      rect = self.content_rect
      self._cruise_mode.render(rl.Rectangle(rect.x, rect.y, rect.width, CRUISE_MODE_HEIGHT))
      used = CRUISE_MODE_HEIGHT + SPACING
      self._trips.render(rl.Rectangle(rect.x, rect.y + used, rect.width, rect.height - used))
    else:
      super()._render_home_content()

  def _render_header(self):
    font = gui_app.font(FontWeight.MEDIUM)

    version_text_width = self.header_rect.width

    if self.update_available:
      version_text_width -= self.update_notif_rect.width

      highlight_color = rl.Color(75, 95, 255, 255) if self.current_state == HomeLayoutState.UPDATE else rl.Color(54, 77, 239, 255)
      rl.draw_rectangle_rounded(self.update_notif_rect, 0.3, 10, highlight_color)

      text = tr("UPDATE")
      text_size = measure_text_cached(font, text, HEAD_BUTTON_FONT_SIZE)
      text_x = self.update_notif_rect.x + (self.update_notif_rect.width - text_size.x) // 2
      text_y = self.update_notif_rect.y + (self.update_notif_rect.height - text_size.y) // 2
      rl.draw_text_ex(font, text, rl.Vector2(int(text_x), int(text_y)), HEAD_BUTTON_FONT_SIZE, 0, rl.WHITE)

    if self.alert_count > 0:
      version_text_width -= self.alert_notif_rect.width

      highlight_color = rl.Color(255, 70, 70, 255) if self.current_state == HomeLayoutState.ALERTS else rl.Color(226, 44, 44, 255)
      rl.draw_rectangle_rounded(self.alert_notif_rect, 0.3, 10, highlight_color)

      alert_text = trn("{} ALERT", "{} ALERTS", self.alert_count).format(self.alert_count)
      text_size = measure_text_cached(font, alert_text, HEAD_BUTTON_FONT_SIZE)
      text_x = self.alert_notif_rect.x + (self.alert_notif_rect.width - text_size.x) // 2
      text_y = self.alert_notif_rect.y + (self.alert_notif_rect.height - text_size.y) // 2
      rl.draw_text_ex(font, alert_text, rl.Vector2(int(text_x), int(text_y)), HEAD_BUTTON_FONT_SIZE, 0, rl.WHITE)

    if self.update_available or self.alert_count > 0:
      version_text_width -= SPACING * 1.5

    version_right = self.header_rect.x + self.header_rect.width
    version_left = version_right - version_text_width

    brand = "sunnypilot"
    description = self.params.get("UpdaterCurrentDescription") or ""

    desc_width = 0
    if description:
      desc_size = measure_text_cached(gui_app.font(FontWeight.NORMAL), description, BRAND_FONT_SIZE)
      desc_width = desc_size.x
      desc_rect = rl.Rectangle(version_right - desc_width, self.header_rect.y, desc_width, self.header_rect.height)
      gui_label(desc_rect, description, BRAND_FONT_SIZE, rl.WHITE, alignment=TextAlignment.RIGHT)

    brand_size = measure_text_cached(gui_app.font(FontWeight.AUDIOWIDE), brand, BRAND_FONT_SIZE)
    spacing = BRAND_DESC_SPACING if description else 0
    brand_x = version_right - desc_width - spacing - brand_size.x
    brand_rect = rl.Rectangle(max(version_left, brand_x), self.header_rect.y, brand_size.x, self.header_rect.height)
    gui_label(brand_rect, brand, BRAND_FONT_SIZE, rl.WHITE, font_weight=FontWeight.AUDIOWIDE)
