# Setup Google Benchmark
git clone https://github.com/google/benchmark.git
cd benchmark
cmake -E make_directory "build"
# cmake -E chdir "build" cmake -DBENCHMARK_DOWNLOAD_DEPENDENCIES=on -DCMAKE_BUILD_TYPE=Release ../
cmake -DBENCHMARK_DOWNLOAD_DEPENDENCIES=on -DCMAKE_BUILD_TYPE=Release -S . -B "build" # For cmake 3.13
cmake --build "build" --config Release
cmake -E chdir "build" ctest --build-config Release

# Setup Google Test
# Dependency of Google Benchmark
# Somehow the included CMake script from Google Benchmark doesn't set it up correctly
git clone https://github.com/google/googletest.git
cd -

# Setup gpreftools
git clone https://github.com/gperftools/gperftools
cd gperftools
if [ ! -d "./build" ]; then
    mkdir ./build
fi
cmake -S . -B build
cmake --build build
cd -
