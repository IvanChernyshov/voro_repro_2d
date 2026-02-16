#!/usr/bin/env python3
"""
Generate the 2D repro input (id x y r) using NumPy, mirroring the style used
in the 3D repro repo.

Default matches:
  rng = np.random.default_rng(1)
  pts = rng.uniform(0.0, 8.0, size=(25, 2))
  radii = rng.uniform(0.1, 0.5, size=(25,))
"""

import argparse
import numpy as np
from pathlib import Path

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--n', type=int, default=25)
    ap.add_argument('--L', type=float, default=8.0)
    ap.add_argument('--out', type=Path, default=Path('data/input_2d.txt'))
    args = ap.parse_args()

    rng = np.random.default_rng(args.seed)
    pts = rng.uniform(0.0, args.L, size=(args.n, 2))
    radii = rng.uniform(0.1, 0.5, size=(args.n,))

    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open('w') as f:
        for i, ((x, y), r) in enumerate(zip(pts, radii)):
            f.write(f'{i} {x:.17g} {y:.17g} {r:.17g}\n')

if __name__ == '__main__':
    main()
