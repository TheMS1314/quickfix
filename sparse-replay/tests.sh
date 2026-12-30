#!/usr/bin/env bash
set -eu
d=repo/src/C++
g++ -std=c++17 -O0 -I$d -I$d/test -Irepo/UnitTest++/src runner.cpp $d/test/{TestHelper,SessionTestCase,MemoryStoreTestCase,FileStoreTestCase,FileStoreFactoryTestCase}.cpp build/UnitTest++/libUnitTest++.a -Lbuild/src/C++ -lquickfix -pthread -o "$1"
