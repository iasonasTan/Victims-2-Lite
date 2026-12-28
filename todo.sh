#!/bin/bash
find src/ include/ -type f -exec sh -c 'ls {} && cat {} | grep "TODO"' \;
