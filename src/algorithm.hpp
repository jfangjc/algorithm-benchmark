#pragma once

#include <vector>
#include "graphgen.hpp"

class Algorithm {
public:
    virtual ~Algorithm() = default;
    virtual std::vector<int> findPath(const Matrix& graph, int start, int end) = 0;
    virtual const char* getName() const = 0;
};
