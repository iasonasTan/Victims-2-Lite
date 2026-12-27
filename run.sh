#!/bin/bash
source variables.sh

# Run generated executable
cd "$OUT_DIR"
"./$OUT_FILE"
