#!/usr/bin/env python3
import argparse
import re
import sys
from pathlib import Path

def parse(path: Path):
    txt = path.read_text(errors="replace")

    m = re.search(r"Total area sum:\s*([+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)\s*\(expected\s*([+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)\)", txt)
    if not m:
        raise ValueError("Could not parse 'Total area sum' line")
    area = float(m.group(1))
    expected = float(m.group(2))

    m2 = re.search(r"Reciprocity violations:\s*(\d+)", txt)
    if not m2:
        raise ValueError("Could not parse 'Reciprocity violations' line")
    viol = int(m2.group(1))

    return area, expected, viol

def is_pass(area: float, expected: float, viol: int, tol: float) -> bool:
    return abs(area - expected) <= tol and viol == 0

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("path", type=Path)
    ap.add_argument("--expect", choices=["pass", "broken"], default=None)
    ap.add_argument("--tol", type=float, default=1e-6)
    ap.add_argument("--soft", action="store_true", help="Never fail (informational only)")
    args = ap.parse_args()

    try:
        area, expected, viol = parse(args.path)
    except Exception as e:
        print(f"[check_output] ERROR: {e}", file=sys.stderr)
        if args.soft:
            return 0
        return 2

    ok = is_pass(area, expected, viol, args.tol)
    status = "PASS" if ok else "BROKEN"
    print(f"[check_output] {status}  area={area} expected={expected} viol={viol} tol={args.tol}")

    if args.expect == "pass":
        rc = 0 if ok else 1
    elif args.expect == "broken":
        rc = 0 if not ok else 1
    else:
        rc = 0

    if rc != 0 and args.soft:
        return 0
    return rc

if __name__ == "__main__":
    raise SystemExit(main())
