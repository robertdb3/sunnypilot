"""Home screen card that shows, and switches, who drives the gas and brake."""
import raylib_nb as rl
from openpilot.selfdrive.ui.sunnypilot.cruise_mode import CruiseMode, alpha_available, get_mode, set_mode
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app, FontWeight, MousePos, TextAlignment
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets import DialogResult, Widget
from openpilot.system.ui.widgets.confirm_dialog import ConfirmDialog
from openpilot.system.ui.widgets.label import gui_label

SWITCH_WIDTH = 720
PADDING = 25

ALPHA_COLOR = rl.Color(214, 98, 0, 255)
ICBM_COLOR = rl.Color(23, 134, 68, 255)
STOCK_COLOR = rl.Color(70, 70, 70, 255)
SWITCH_COLOR = rl.Color(0, 0, 0, 110)
SELECTED_COLOR = rl.Color(255, 255, 255, 255)
SELECTED_TEXT = rl.Color(20, 20, 20, 255)
OTHER_TEXT = rl.Color(255, 255, 255, 230)
DISABLED_TEXT = rl.Color(255, 255, 255, 90)

TITLES = {CruiseMode.ICBM: "ICBM", CruiseMode.ALPHA: "ALPHA GAS & BRAKE", CruiseMode.STOCK: "STOCK CRUISE"}
COLORS = {CruiseMode.ICBM: ICBM_COLOR, CruiseMode.ALPHA: ALPHA_COLOR, CruiseMode.STOCK: STOCK_COLOR}


class CruiseModeCard(Widget):
  def __init__(self):
    super().__init__()
    self._icbm_rect = rl.Rectangle(0, 0, 0, 0)
    self._alpha_rect = rl.Rectangle(0, 0, 0, 0)

  def _render(self, rect: rl.Rectangle):
    mode = get_mode(ui_state.params)
    rl.draw_rectangle_rounded(rect, 0.12, 10, COLORS[mode])

    text = rl.Rectangle(rect.x + 50, rect.y, rect.width - SWITCH_WIDTH - 50 - 2 * PADDING, rect.height)
    if mode != CruiseMode.ALPHA and not alpha_available(ui_state):
      # Alpha is greyed out right after switching builds. Say why it can't be tapped
      gui_label(rl.Rectangle(text.x, rect.y + 112, text.width, 50), tr("Start the car once to unlock Alpha"), 40, rl.WHITE)
      text = rl.Rectangle(text.x, rect.y + 32, text.width, 75)
    gui_label(text, tr(TITLES[mode]), 68, rl.WHITE, font_weight=FontWeight.BOLD)

    switch = rl.Rectangle(rect.x + rect.width - SWITCH_WIDTH - PADDING, rect.y + PADDING, SWITCH_WIDTH, rect.height - 2 * PADDING)
    rl.draw_rectangle_rounded(switch, 0.25, 10, SWITCH_COLOR)
    half = switch.width / 2
    self._icbm_rect = rl.Rectangle(switch.x, switch.y, half, switch.height)
    self._alpha_rect = rl.Rectangle(switch.x + half, switch.y, half, switch.height)
    self._render_option(self._icbm_rect, tr("ICBM"), mode == CruiseMode.ICBM, True)
    self._render_option(self._alpha_rect, tr("Alpha"), mode == CruiseMode.ALPHA, alpha_available(ui_state))

  @staticmethod
  def _render_option(rect: rl.Rectangle, text: str, selected: bool, available: bool):
    if selected:
      rl.draw_rectangle_rounded(rl.Rectangle(rect.x + 8, rect.y + 8, rect.width - 16, rect.height - 16), 0.25, 10, SELECTED_COLOR)
    color = SELECTED_TEXT if selected else OTHER_TEXT if available else DISABLED_TEXT
    gui_label(rect, text, 58, color, font_weight=FontWeight.BOLD, alignment=TextAlignment.CENTER)

  def _handle_mouse_release(self, mouse_pos: MousePos):
    super()._handle_mouse_release(mouse_pos)
    point = rl.Vector2(mouse_pos.x, mouse_pos.y)
    mode = get_mode(ui_state.params)
    if rl.check_collision_point_rec(point, self._icbm_rect) and mode != CruiseMode.ICBM:
      set_mode(ui_state, CruiseMode.ICBM)
    elif rl.check_collision_point_rec(point, self._alpha_rect) and mode != CruiseMode.ALPHA and alpha_available(ui_state):
      gui_app.push_widget(ConfirmDialog(
        tr("Use Alpha gas and brake? It is experimental. Stay ready to brake at any time."), tr("Use Alpha"),
        callback=lambda result: set_mode(ui_state, CruiseMode.ALPHA) if result == DialogResult.CONFIRM else None))
