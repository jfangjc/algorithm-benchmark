#include "benchmark.hpp"

#include <cstdint>
#include <gperftools/malloc_hook.h>
#include <benchmark/benchmark.h>

#include "algorithm.hpp"
#include "graphgen.hpp"

static long g_max_nodes;
static double g_ratio;
static bool g_weighted;
static bool g_directed;
static std::shared_ptr<Algorithm> g_algorithm;

static uint64_t memory_current = 0;
static auto new_hook = [](const void*, size_t size) {  memory_current += size; };

static void BENCHMARK_algorithm(benchmark::State &state) {
    uint64_t memory_before = memory_current;
    // Main benchmark
    for (auto _ : state) {
        state.PauseTiming();
        Matrix graph = GraphGenerator::generate(state.range(0), state.range(1), state.range(2), state.range(3));
        // Memory usage hook
        MallocHook::AddNewHook(new_hook);
        state.ResumeTiming();

        benchmark::DoNotOptimize(g_algorithm->findPath(graph, 0, state.range(0) - 1));

        state.PauseTiming();
        MallocHook::RemoveNewHook(new_hook);
        state.ResumeTiming();
    }

    // state.SetComplexityN(state.range(0));
    state.counters["memory (bytes)"] = (double)(memory_current - memory_before) / state.iterations();
}

static void CustomArguments(benchmark::internal::Benchmark* benchmark) {
    // Increment nodes count
    uint64_t step = 10;
    for (int i = 10; i <= g_max_nodes; i += step){
        benchmark->Args({i, (long)(i * i * g_ratio), g_weighted, g_directed})->Iterations(50);
        if (i == step * 10 ) {
            step *= 10;
        }
    }
}

void Benchmark::start(std::shared_ptr<Algorithm> algorithm, long max_nodes, double ratio, bool weighted, bool directed) {
    g_algorithm = algorithm;
    g_max_nodes = max_nodes;
    g_ratio = ratio;
    g_weighted = weighted;
    g_directed = directed;

    // BENCHMARK(BENCHMARK_algorithm)->Apply(CustomArguments)->Complexity();
    BENCHMARK(BENCHMARK_algorithm)->Apply(CustomArguments);
}
