"""Compare the host C++ formatter with Python's binary16 codec."""
import math
from pathlib import Path
import struct
import subprocess
import sys

exe = Path(sys.argv[1]).resolve()
lines = subprocess.check_output([exe], text=True).splitlines()
if len(lines) != 65536:
    raise RuntimeError('missing samples')
for bits, line in enumerate(lines):
    value, = struct.unpack('>e', bits.to_bytes(2, 'big'))
    expected = f'{bits:04X}\t{value:.5G}'
    if line != expected:
        raise ValueError((line, expected))
    if math.isfinite(value) and struct.pack('>e', float(line.split()[1])) != bits.to_bytes(2, 'big'):
        raise ValueError(f'failed round trip {line}')
print('PASS: 65536 binary16 bit patterns including signed zero, subnormals, infinity and NaN')
