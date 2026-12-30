#!/usr/bin/env bash
set -eu
root=$PWD
mkdir -p "$1"/run/{store,log}
ln -sfn "$root/repo/spec" "$1/spec"
cd "$1/run"
LD_LIBRARY_PATH="$root/$1" "$root/$2"
