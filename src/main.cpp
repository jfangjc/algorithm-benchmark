#include "cli.hpp"
#include <benchmark/benchmark.h>

int main(int argc, char** argv) {
    benchmark::MaybeReenterWithoutASLR(argc, argv);

    cli::run();

    benchmark::Initialize(&argc, argv);
    benchmark::RunSpecifiedBenchmarks();

    return 0;
}
