#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o code/hunt687b code/hunt687b.c -lm
gcc -O2 -o code/hunt687c code/hunt687c.c -lm
python3 code/verify.py
