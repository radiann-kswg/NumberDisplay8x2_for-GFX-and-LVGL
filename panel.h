#pragma once
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "glyphs.h"

namespace panel {
enum Type { INT8_WORD, FP16_WORD };

struct Text {
  Type type;
  bool valid, ov;
  char dec[16], hex[5];
};

// The receiver supplies a stable, checked word and an explicit type.
inline Text format(Type type, uint16_t word, bool good, bool pathOV) {
  Text t = {type, false, false, {}, {}};
  if (!good) return t;
  if (type == INT8_WORD) {
    if (word > 127 && word < 0xff80) return t;
    const int value = int(word & 255) - ((word & 128) ? 256 : 0);
    snprintf(t.dec, sizeof t.dec, "%d", value);
    snprintf(t.hex, sizeof t.hex, "%02X", unsigned(word & 255));
  } else if (type == FP16_WORD) {
    const int exp = (word >> 10) & 31;
    const int frac = word & 1023;
    const bool neg = (word & 0x8000) != 0;
    if (exp == 31) strcpy(t.dec, frac ? "NAN" : neg ? "-INF" : "INF");
    else if (!exp && !frac) strcpy(t.dec, neg ? "-0" : "0");
    else {
      const double mag = exp ? ldexp(1024 + frac, exp - 25) : ldexp(frac, -24);
      const int len = snprintf(t.dec, sizeof t.dec, "%.5G", neg ? -mag : mag);
      if (len <= 0 || len > 11 || strspn(t.dec, "0123456789E+-.") != size_t(len))
        return Text{type, false, false, {}, {}};
    }
    snprintf(t.hex, sizeof t.hex, "%04X", unsigned(word));
  } else return t;
  t.valid = true;
  t.ov = pathOV;
  return t;
}

// Raw one-byte input from a test fixture. A real 16-line input uses format()
// directly so a bad sign extension cannot be silently repaired.
inline Text fromByte(uint8_t byte, bool good, bool pathOV) {
  return format(INT8_WORD, byte & 128 ? 0xff00 | byte : byte, good, pathOV);
}

struct Frame {
  uint8_t bits[64 * 16]; // 128 x 64, MSB first

  void draw(const Text& t) {
    memset(bits, 0, sizeof bits);
    label(2, 1, t.type == INT8_WORD ? "INT8" : "FP16");
    label(100, 1, !t.valid ? "ERR" : t.ov ? "OV" : "OK");
    memset(bits + 14 * 16, 255, 16);
    if (!t.valid) return;
    row(16, "DEC", t.dec);
    row(40, "HEX", t.hex);
  }

 private:
  void row(int y, const char* name, const char* value) {
    const int n = int(strlen(value));
    int scale = n <= 6 ? 2 : 1;
    label(2, y + 6, name);
    label(128 - n * 8 * scale, y + (scale == 1 ? 6 : 0), value, scale);
  }
  void label(int x, int y, const char* s, int scale = 1) {
    for (; *s; ++s, x += 8 * scale) {
      const char* code = strchr(codes, *s);
      if (!code || x < 0 || x + 8 * scale > 128) return;
      const uint8_t* glyph = glyphs[code - codes];
      for (int j = 0; j < 12 * scale; ++j)
        for (int i = 0; i < 8 * scale; ++i)
          if (glyph[j / scale] & (128 >> (i / scale)))
            bits[(y + j) * 16 + (x + i) / 8] |= 128 >> ((x + i) & 7);
    }
  }
};

// The non-const overload reads the bitmap from RAM, also on AVR.
template<class GFX>
void showGFX(GFX& screen, Frame& frame, uint16_t ink, uint16_t paper) {
  screen.drawBitmap(0, 0, frame.bits, 128, 64, ink, paper);
}
}
