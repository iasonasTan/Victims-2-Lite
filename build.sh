#!/bin/bash
source variables.sh

# Clear old out
if [[ -d "$OUT_DIR" ]] ; then
    rm -rf "$OUT_DIR"
fi

# Create out dir
mkdir "$OUT_DIR"

# Compile source
gcc --include-directory="$INCLUDE_DIR" \
    $(find "$SRC_DIR" -type f -name "*.c") \
    -o "$OUT_FILE"

# Copy res
cp -r "$RES_DIR"/* "$OUT_DIR"
