#!/usr/bin/env bash
set -euo pipefail
# Run in an extracted copy. The recorded evidence stays in the parent directory.
mkdir rerun
cp tests.sh extras.sh run.sh runner.cpp trace.cpp bench.cpp measure.py tests.patch store.patch rerun/
cd rerun
git clone -q https://github.com/meetalbert/quickfix.git repo
git -C repo checkout --detach 453d425873391363ac9e11d367e0f20e381a6665
cmake -G Ninja -S repo -B build -DCMAKE_BUILD_TYPE=Release -DHAVE_CXX17=ON
ninja -C build -j4 quickfix UnitTest++
mkdir base fixed
cp -L build/src/C++/libquickfix.so.16 base/
bash tests.sh original
bash run.sh base original | tee clean.log
git -C repo apply ../tests.patch
bash tests.sh tests
if bash run.sh base tests >red.log; then echo 'Expected original failures'; exit 1; fi
cat red.log
grep -q '2 out of 128 tests failed' red.log
grep -q 'Failure in resendAfterMissingBegin' red.log
grep -q 'Failure in sparseRangeMemoryStore' red.log
git -C repo apply ../store.patch
ninja -C build -j4 quickfix
cp -L build/src/C++/libquickfix.so.16 fixed/
bash run.sh fixed tests | tee green.log
bash extras.sh
diff -w ../base.trace base.trace
diff -w ../fixed.trace fixed.trace
python3 measure.py | tee results.txt
