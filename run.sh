#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
python3 alt_verify.py
g++ -O2 -o /tmp/beam1191q3 beam.cpp && echo "beam.cpp compiles"
