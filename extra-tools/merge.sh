#!/bin/bash
# Make a single merged binary for one-shot flashing.
# Usage: extra-tools/merge.sh [BUILD_DIR] [OUTPUT]
# Output defaults to build/lalandeos-merged.bin.
# Flash it with: esptool.py --chip esp32s3 --port /dev/ttyACM0 write_flash 0x0 <output>
# Do NOT flash a merged binary at 0x10000, and do NOT flash an app-only
# binary at 0x0 — see OPERATIONS.md §4.
set -euo pipefail
BUILD_DIR="${1:-./build}"
OUT="${2:-$BUILD_DIR/lalandeos-merged.bin}"
if [ ! -f "$BUILD_DIR/flasher_args.json" ]; then
  echo "ERROR: $BUILD_DIR/flasher_args.json missing. Run 'idf.py build' first." >&2
  exit 1
fi
if command -v idf.py >/dev/null 2>&1; then
  idf.py merge-bin -o "$OUT"
else
  python3 - "$BUILD_DIR" "$OUT" <<'PY'
import json, os, subprocess, sys
build, out = sys.argv[1], sys.argv[2]
args = json.load(open(f"{build}/flasher_args.json"))
cmd = ["esptool.py", "--chip", "esp32s3", "merge_bin", "--flash_mode", "dio",
       "--flash_size", "16MB", "-o", out]
for off, f in args["flash_files"].items():
    path = f if os.path.isabs(f) else os.path.join(build, f)
    cmd += [off, path]
print(" ".join(cmd))
subprocess.run(cmd, check=True)
PY
fi
echo "Merged binary: $OUT"
ls -lh "$OUT"
