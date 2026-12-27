#!/bin/bash
source variables.sh

rm "$RELEASE_NAME"
cd "$OUT_DIR"
zip -r "../$RELEASE_NAME" .
