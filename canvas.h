#pragma once
#include <lvgl.h>
#include "panel.h"

namespace panel {
// LVGL 9, 128x64 RGB565 canvas. Call on the UI thread.
inline void showLVGL(lv_obj_t* canvas, const Frame& frame, lv_color_t ink, lv_color_t paper) {
  lv_canvas_fill_bg(canvas, paper, LV_OPA_COVER);
  for (int y = 0; y < 64; ++y)
    for (int x = 0; x < 128; ++x)
      if (frame.bits[y * 16 + x / 8] & (128 >> (x & 7)))
        lv_canvas_set_px(canvas, x, y, ink, LV_OPA_COVER);
  lv_obj_invalidate(canvas);
}
}
