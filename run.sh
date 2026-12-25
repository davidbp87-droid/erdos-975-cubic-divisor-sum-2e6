#!/bin/sh
set -e
cd "$(dirname "$0")"
g++ -O2 -o solve solve.cpp
nice -n 10 ./solve 200000 > /tmp/erdos975_small.log
grep -q "X=200000 T=3825024" /tmp/erdos975_small.log
python3 alt_verify.py results.json
python3 verify.py
echo "RUN.SH PASS"
