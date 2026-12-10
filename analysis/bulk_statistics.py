#!/usr/bin/env python3
"""Summarize ordinary descrambled records; not a test that proves encryption."""
import argparse
import json
import zlib
from pathlib import Path
import numpy as np

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('input', type=Path)
a = p.parse_args()
raw = np.fromfile(a.input, dtype=np.uint8)
if not raw.size or raw.size % 640:
    p.error('Input must contain complete 640-byte records')
f = raw.reshape(-1, 640)
b = f[np.all(f[:, 48:50] == 0, axis=1), 52:636]
if len(b) == 0:
    p.error('No ordinary records with descrambled identifier 0000')
counts = np.bincount(b.ravel(), minlength=256)
prob = counts[counts > 0] / b.size
bits = np.unpackbits(b, axis=1)
blocks = np.ascontiguousarray(b[:, :576]).reshape(-1, 16)
unique = len(np.unique(blocks, axis=0))
print(json.dumps({
    'ordinary_records': len(b),
    'payload_bytes': b.size,
    'entropy_bits_per_byte': float(-(prob * np.log2(prob)).sum()),
    'ones_fraction': float(bits.mean()),
    'adjacent_bit_agreement_within_records': float((bits[:, 1:] == bits[:, :-1]).mean()),
    'successive_record_agreement': float((bits[1:] == bits[:-1]).mean()) if len(bits) > 1 else None,
    'zlib_compressed_to_original_ratio': len(zlib.compress(b.tobytes())) / b.size,
    'aligned_128bit_blocks': len(blocks),
    'duplicate_128bit_blocks': len(blocks) - unique,
}, indent=2))
