#!/bin/bash -eu

$CXX $CXXFLAGS -I. \
  fuzz/fuzz_json.c \
  -o "$OUT/fuzz_json" \
  $LIB_FUZZING_ENGINE

cp fuzz/json.dict "$OUT/fuzz_json.dict"
