#!/usr/bin/env python3
"""Experimental post-Viterbi descrambler for the existing COSMOS 2518 640-byte records.
The mask is verified on static records from byte 3 through 635 inclusive.
The same mask is applied to this span in other records as a candidate transformation.
The first 3 and last 4 bytes are preserved verbatim; their scrambling status is unknown.
No data are discarded. Requires NumPy.
"""
import argparse
import csv
from pathlib import Path
import numpy as np


def pn_mask():
    # First 13 transmitted-order mask bits at record byte 3 (MSB first).
    bits = [int(x) for x in f'{0x1ade:013b}']
    for i in range(13, (636-3)*8):
        bits.append(bits[i-9] ^ bits[i-10] ^ bits[i-12] ^ bits[i-13])
    return np.packbits(np.array(bits, dtype=np.uint8))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('input', type=Path)
    p.add_argument('output', type=Path)
    args = p.parse_args()
    raw = np.fromfile(args.input, np.uint8)
    if not raw.size or raw.size % 640:
        p.error('Input must contain complete 640-byte records')
    frames = raw.reshape(-1,640)
    out = frames.copy()
    out[:,3:636] ^= pn_mask()
    out.tofile(args.output)
    indices = np.flatnonzero((frames[:,48]==0x16)&(frames[:,49]==0xa8))
    s = out[indices,118:246]
    valid = np.all((s==0x0f)|(s==0xf0), axis=1)
    bits = (s>>7)&1
    fields = np.packbits(bits,axis=1)
    fields[valid].tofile(str(args.output)+'.service128')
    with open(str(args.output)+'.service.csv','w',newline='') as fp:
        w=csv.writer(fp)
        w.writerow(['record_index_zero_based','pair_encoding_valid','counter_candidate','field_hex_if_valid'])
        for i,v,b,h in zip(indices,valid,bits,fields):
            w.writerow([int(i),int(v),int(b[96:107] @ (1<<np.arange(11))) if v else '',h.tobytes().hex() if v else ''])
    print(f'Records: {len(out)}; 16A8 records: {len(indices)}; valid complementary-pair fields: {valid.sum()}')
    print(f'Output: {args.output}; service fields: {args.output}.service128 and .service.csv')
    print('Bytes 0–2 and 636–639 preserved unmodified. Other frame types remain experimental.')

if __name__=='__main__': main()
