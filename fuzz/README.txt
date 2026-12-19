cmake -S . -B build-fuzz -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DLIBURDF_BUILD_FUZZ_TESTS=ON -DCMAKE_BUILD_TYPE=RelWithDebInfo

cmake --build build-fuzz --target urdf_fuzzer

.\build-fuzz\fuzz\urdf_fuzzer.exe fuzz\corpus -print_pcs=1 -fork=2 -ignore_crashes=1 -artifact_prefix=crash/ -seed=3918206239  -max_len=1638487 -only_ascii=1 -mutate_depth=20 -max_total_time=1000 -jobs=3 -print_final_stats=1 

- More Info :https://releases.llvm.org/3.8.1/docs/LibFuzzer.html