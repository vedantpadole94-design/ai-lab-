#!/bin/bash
set -e
mkdir -p build && cd build
cmake .. > /dev/null
make -j4
cd ..
for d in Problem_*; do
    echo "==================== $d ===================="
    ./build/$d
done
