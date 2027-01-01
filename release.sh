#!/bin/bash
source variables.sh

if [[ -f "$RELEASE_NAME" ]] ; then
    echo "Removing old release"
    rm "$RELEASE_NAME"
fi

echo "Changing working directory to output directory"
cd "$OUT_DIR"

echo "Zipping release to $RELEASE_NAME"
zip -r -q "../$RELEASE_NAME" .
