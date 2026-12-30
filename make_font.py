"""Extract the panel glyphs from the 12px DenkiChip TTF using Pillow."""
from pathlib import Path
import sys
from PIL import ImageFont

chars = "0123456789ABCDEFHIKNOPRTVX.+-"
font = ImageFont.truetype(sys.argv[1], 12)
rows = ['// Derived from x8y12pxDenkiChip, SIL OFL 1.1. See OFL.txt.',
        '#pragma once', '#include <stdint.h>', 'namespace panel {',
        f'static const char codes[] = "{chars}";',
        'static const uint8_t glyphs[][12] = {']
for char in chars:
    x0, y0, _, _ = font.getbbox(char)
    mask = font.getmask(char, mode="1")
    width, height = mask.size
    if x0 < 0 or x0 + width > 8 or y0 < 0 or y0 + height > 12 or not any(mask):
        raise ValueError(char)
    data = [0] * 12
    for y in range(height):
        for x in range(width):
            if mask[y * width + x]:
                data[y0 + y] |= 128 >> (x0 + x)
    rows.append("  {" + ",".join(f"0x{v:02x}" for v in data) + "}, // " + char)
rows += ['};', '}']
Path(__file__).with_name('glyphs.h').write_text('\n'.join(rows) + '\n', encoding='ascii')
