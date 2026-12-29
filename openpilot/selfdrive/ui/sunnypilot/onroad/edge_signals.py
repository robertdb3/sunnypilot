"""
Turn signals and blind spots at the edge of the screen they are about, large enough to catch out of the corner of an eye.

  signal                    green chevrons, blinking
  car in the blind spot     orange glow down that edge
  signalling toward it      the glow turns red and the chevrons white

Only polygons: the device UI renders in software, where a large texture is slow to blend, and a polygon's
gradient costs about half of what draw_rectangle_gradient_h does.
"""
import time

import numpy as np
import raylib_nb as rl

from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.polygon import draw_polygon, Gradient

GREEN = (46, 204, 113)
ORANGE = (255, 150, 0)
RED = (235, 50, 45)
WHITE = (255, 255, 255)

GLOW_WIDTH = 180
GLOW_ALPHA = 200

BLINK_PERIOD = 0.75  # s, as upstream's signal icon
BLINK_ON = 0.6       # fraction of the period at full brightness
DIM_ALPHA = 60

CENTER_Y = 0.6       # fraction of the height: below the AHEAD box, above the driver monitoring icon
EDGE_MARGIN = 95     # from the screen edge to the tip of the outer chevron
HALF_HEIGHT = 80
DEPTH = 70           # from a chevron's tip back to its ends
THICKNESS = 34       # measured along x
SPACING = 66


def chevron(tip_x: float, center_y: float, direction: int) -> np.ndarray:
  """One chevron with its tip at tip_x, pointing left (-1) or right (1)"""
  back = tip_x - direction * DEPTH
  t = direction * THICKNESS
  return np.array([(tip_x, center_y), (back, center_y - HALF_HEIGHT), (back - t, center_y - HALF_HEIGHT), (tip_x - t, center_y),
                   (back - t, center_y + HALF_HEIGHT), (back, center_y + HALF_HEIGHT)], dtype=np.float32)


class EdgeSignal:
  def __init__(self, direction: int):
    self._direction = direction
    self._blinker = False
    self._blindspot = False
    self._blink_start = 0.0

  def update(self, blinker: bool, blindspot: bool) -> None:
    blinker = blinker and ui_state.turn_signals
    if blinker and not self._blinker:
      self._blink_start = time.monotonic()
    self._blinker = blinker
    self._blindspot = blindspot and ui_state.blindspot

  def render(self, rect: rl.Rectangle) -> None:
    left = self._direction < 0

    if self._blindspot:
      color = RED if self._blinker else ORANGE
      edge = rect.x if left else rect.x + rect.width
      inner = edge - self._direction * GLOW_WIDTH
      points = np.array([(edge, rect.y), (inner, rect.y), (inner, rect.y + rect.height), (edge, rect.y + rect.height)], dtype=np.float32)
      # along x, a gradient's first color is at its end
      gradient = Gradient(start=((inner - rect.x) / rect.width, 0.0), end=((edge - rect.x) / rect.width, 0.0),
                          colors=[rl.Color(*color, GLOW_ALPHA), rl.Color(*color, 0)], stops=[0.0, 1.0])
      draw_polygon(rect, points, gradient=gradient)

    if self._blinker:
      phase = (time.monotonic() - self._blink_start) % BLINK_PERIOD / BLINK_PERIOD
      color = rl.Color(*(WHITE if self._blindspot else GREEN), 255 if phase < BLINK_ON else DIM_ALPHA)
      edge = rect.x + EDGE_MARGIN if left else rect.x + rect.width - EDGE_MARGIN
      center_y = rect.y + rect.height * CENTER_Y
      for i in range(2):
        draw_polygon(rect, chevron(edge - self._direction * i * SPACING, center_y, self._direction), color)


class EdgeSignals:
  def __init__(self):
    self._left = EdgeSignal(-1)
    self._right = EdgeSignal(1)

  def update(self) -> None:
    CS = ui_state.sm['carState']
    self._left.update(CS.leftBlinker, CS.leftBlindspot)
    self._right.update(CS.rightBlinker, CS.rightBlindspot)

  def render(self, rect: rl.Rectangle) -> None:
    self._left.render(rect)
    self._right.render(rect)
