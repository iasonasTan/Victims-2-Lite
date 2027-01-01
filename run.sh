#!/bin/bash
source variables.sh

echo "Moving to $OUT_DIR"
cd "$OUT_DIR"

# Run generated executable
echo "Running $OUT_FILE"
"./$OUT_FILE"
