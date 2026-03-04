# voro_repro_2d

> [!NOTE]
> Fixed upstream in Voro++ master ([b0dac57](https://github.com/chr1shr/voro/commit/b0dac575a47af0f90b5b100e6dc199a493c7cb83)) & dev ([6e6b18d](https://github.com/chr1shr/voro/commit/6e6b18dd4adb6310d32cee6d7163667827168e86)).

**2D** analogue of the **3D** repro/fix repo: https://github.com/IvanChernyshov/voro_repro

This repo tests whether the **same cross-platform "radical/power pruning" instability** can be triggered in **Voro++ `dev`** for **2D** (`container_poly_2d`) in a fully periodic box.

Input (`data/input_2d.txt`) is generated with NumPy in the same style as the 3D repro:
`rng = np.random.default_rng(1)`, `uniform([0,8), size=(25,2))`, radii `uniform([0.1,0.5))`
(see `scripts/gen_input_2d.py`).

## Run

Baseline (original Voro++ dev):
```bash
bash ./run.sh out.txt
```

"Aggressive" (often closer to macOS/ARM64 behavior):
```bash
bash ./run_aggressive.sh out_aggr.txt
```

Patched variants apply `patches/0001-inflate-max-radius-nextafter-2d-dev.patch`:
```bash
bash ./run_patched.sh out_patched.txt
bash ./run_aggressive_patched.sh out_aggr_patched.txt
```

## What the program checks

- `Total area sum` should equal `8^2 = 64` for a correct periodic tessellation.
- `Reciprocity violations` should be `0` when considering neighbor IDs in `[0, N-1]`.

## Local result (Linux x86_64)

With the included dataset (seed=1):
- baseline `-O2` is OK (`Total area sum: 64`, `Reciprocity violations: 0`)
- "aggressive" `-O3 -march=native` reproduces the issue (`Total area sum: 74.708`, `Reciprocity violations: 3`)
- the patched build restores correctness under the same flags
