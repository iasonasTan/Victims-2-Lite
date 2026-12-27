#!/bin/bash
source variables.sh
set -e

# $1 is the compile type [debug, release]
COMPILER_ARGS=""
if [[ $1 == "debug" ]] ; then
    COMPILER_ARGS="-g -O0"
fi

# Clear old out
if [[ -d "$OUT_DIR" ]] ; then
    rm -rf "$OUT_DIR"
fi

# Create out dir
mkdir "$OUT_DIR"

# Compile source
gcc $COMPILER_ARGS $LIBRARIES --include-directory="$INCLUDE_DIR" \
    $(find "$SRC_DIR" -type f -name "*.c") \
    -o "$OUT_DIR/$OUT_FILE"

# Copy res
cp -r "$RES_DIR"/* "$OUT_DIR"
