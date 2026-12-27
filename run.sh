#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
python3 alt_verify.py
gcc -O2 -o /tmp/greedy_check1191 greedy_check.c -lm && nice -n 10 /tmp/greedy_check1191
g++ -O2 -o /tmp/beam1191q3 beam.cpp && echo "beam.cpp compiles"
