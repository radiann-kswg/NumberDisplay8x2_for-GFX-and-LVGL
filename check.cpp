#include "panel.h"
#include <assert.h>

int main(int argc, char** argv) {
  using namespace panel;
  Frame frame;
  if (argc == 2) {
    FILE* fp = fopen(argv[1], "wb");
    if (!fp) return 1;
    const Text samples[] = {
      format(INT8_WORD, 8, true, false), format(FP16_WORD, 0xc380, true, false),
      format(INT8_WORD, 0xff96, true, true), format(FP16_WORD, 0x66c1, true, false),
      format(INT8_WORD, 2, false, false), format(FP16_WORD, 0x8001, true, false)
    };
    for (const auto& sample : samples) {
      frame.draw(sample);
      if (fwrite(frame.bits, sizeof frame.bits, 1, fp) != 1) return 1;
    }
    return fclose(fp);
  }
  for (unsigned i = 0; i < 65536; ++i) {
    const Text n = format(INT8_WORD, i, true, false);
    const bool signOK = i <= 127 || i >= 0xff80;
    assert(n.valid == signOK);
    if (signOK) {
      assert(atoi(n.dec) == (i < 128 ? int(i) : int(i) - 65536));
      assert(strlen(n.hex) == 2 && strtoul(n.hex, nullptr, 16) == (i & 255));
      const Text raw = fromByte(i & 255, true, false);
      assert(!strcmp(n.dec, raw.dec) && !strcmp(n.hex, raw.hex));
      frame.draw(n);
    }
    const Text h = format(FP16_WORD, i, true, false);
    assert(h.valid && strlen(h.hex) == 4 && strtoul(h.hex, nullptr, 16) == i);
    assert(strlen(h.dec) <= 11);
    assert(strspn(h.dec, codes) == strlen(h.dec) && strspn(h.hex, codes) == 4);
    frame.draw(h);
    printf("%s\t%s\n", h.hex, h.dec);
  }
  for (const char* c = codes; *c; ++c) assert(strchr(c + 1, *c) == nullptr);
  const Text bad = format(FP16_WORD, 0xc380, false, true);
  assert(!bad.valid && !bad.dec[0] && !bad.hex[0] && !bad.ov);
  frame.draw(bad);
  for (unsigned i = 16 * 16; i < sizeof frame.bits; ++i) assert(!frame.bits[i]);
}
