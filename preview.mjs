// Capture the six actual 1-bit frames from check.cpp, with a simulated panel palette.
import { readFileSync, writeFileSync } from 'node:fs';
import { crc32, deflateSync } from 'node:zlib';

const frames = readFileSync(process.argv[2]);
if (frames.length !== 6 * 1024) throw new Error('expected six 128x64 frames');
const scale = 3, width = 2 * 142 * scale, height = 3 * 78 * scale;
const raw = Buffer.alloc((1 + width * 3) * height);
for (let y = 0; y < height; ++y) {
  for (let x = 0; x < width; ++x) {
    const col = Math.floor(x / scale), row = Math.floor(y / scale);
    const n = Math.floor(row / 78) * 2 + Math.floor(col / 142);
    const i = col % 142 - 7, j = row % 78 - 7;
    const ink = n === 4 ? 0xff795b : n === 2 ? 0xffc764 : 0x8bffdd;
    let rgb = 0x172533;
    if (i >= -3 && i < 131 && j >= -3 && j < 67) rgb = 0x071318;
    if (i >= 0 && i < 128 && j >= 0 && j < 64 &&
        (frames[n * 1024 + j * 16 + (i >> 3)] & (128 >> (i & 7)))) rgb = ink;
    raw.writeUIntBE(rgb, y * (1 + width * 3) + 1 + x * 3, 3);
  }
}
function chunk(tag, bytes) {
  const block = Buffer.alloc(12 + bytes.length);
  block.writeUInt32BE(bytes.length);
  block.write(tag, 4);
  bytes.copy(block, 8);
  block.writeUInt32BE(crc32(block.subarray(4, -4)), block.length - 4);
  return block;
}
const header = Buffer.alloc(13);
header.writeUInt32BE(width);
header.writeUInt32BE(height, 4);
header[8] = 8;
header[9] = 2;
writeFileSync(new URL('preview.png', import.meta.url), Buffer.concat([
  Buffer.from('89504e470d0a1a0a', 'hex'), chunk('IHDR', header),
  chunk('IDAT', deflateSync(raw)), chunk('IEND', Buffer.alloc(0))
]));
