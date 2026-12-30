#include <Adafruit_GFX.h>
#include <cassert>
#include <initializer_list>
#include "canvas.h"

int main() {
  using namespace panel;
  lv_init();
  auto* display = lv_display_create(128, 64);
  auto* canvas = lv_canvas_create(lv_display_get_screen_active(display));
  alignas(8) static uint8_t pixels[128 * 64 * 2];
  lv_canvas_set_buffer(canvas, pixels, 128, 64, LV_COLOR_FORMAT_RGB565);
  GFXcanvas1 screen(128, 64);
  Frame frame;
  for (auto t : {format(INT8_WORD, 0xff96, true, true),
                 format(FP16_WORD, 0x8001, true, false),
                 format(FP16_WORD, 0, false, true)}) {
    frame.draw(t);
    showGFX(screen, frame, 1, 0);
    showLVGL(canvas, frame, lv_color_hex(0xffffff), lv_color_hex(0));
    for (int y = 0; y < 64; ++y) {
      for (int x = 0; x < 128; ++x) {
        bool on = frame.bits[y * 16 + x / 8] & (128 >> (x % 8));
        assert(screen.getPixel(x, y) == on);
        int offset = 2 * (128 * y + x);
        assert(pixels[offset] == (on ? 255 : 0));
        assert(pixels[offset + 1] == (on ? 255 : 0));
      }
    }
  }
  lv_deinit();
  puts("GFXcanvas1 + lv_canvas: 24576 pixels each matched");
}
