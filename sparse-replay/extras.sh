set -eu
d=repo/src/C++
g++ -std=c++17 -O3 -I$d bench.cpp -Lbuild/src/C++ -lquickfix -pthread -o bench
g++ -std=c++17 -O0 -I$d -I$d/test -Irepo/UnitTest++/src trace.cpp $d/test/TestHelper.cpp build/UnitTest++/libUnitTest++.a -Lbuild/src/C++ -lquickfix -pthread -o trace
for ver in base fixed; do bash run.sh "$ver" trace >"$ver.trace"; done
