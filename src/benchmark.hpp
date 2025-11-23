#pragma once

#include "algorithm.hpp"
#include <memory>

class Benchmark {
public:
    static void start(std::shared_ptr<Algorithm> algorithm, long max_nodes, double ratio, bool weighted, bool directed, bool detail);
};
