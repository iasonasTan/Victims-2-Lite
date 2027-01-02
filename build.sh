#!/bin/bash
source variables.sh
set -e

# $1 is the compile type [debug, release]
COMPILER_ARGS=""
if [[ $1 == "debug" ]] ; then
    echo "Source will be compiled with no optimization for debugging."
    COMPILER_ARGS="-g -O0"
fi

# Clear old out
if [[ -d "$OUT_DIR" ]] ; then
    echo "Clearing old output"
    rm -rf "$OUT_DIR"
fi

# Create out dir
echo "Creating output directory"
mkdir "$OUT_DIR"

# Compile source
echo "Compiling source"
gcc $COMPILER_ARGS -Wall -Wextra -Wpedantic $LIBRARIES --include-directory="$INCLUDE_DIR" \
    $(find "$SRC_DIR" -type f -name "*.c") \
    -o "$OUT_DIR/$OUT_FILE"

# Copy res
echo "Copying resources"
cp -r "$RES_DIR"/* "$OUT_DIR"

echo "All done!"
