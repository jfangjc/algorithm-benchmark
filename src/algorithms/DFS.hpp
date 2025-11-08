#pragma once

#include "../algorithm.hpp"
#include "../graphgen.hpp"
#include <vector>

static void dfs(const Matrix &graph, std::vector<bool> &visited, int curr, std::vector<int> &res) {
    visited[curr] = true;
    res.push_back(curr);
    for (size_t i = 0; i < graph.size(); i++) {
        if (!visited[i] && graph[curr][i]) {
            dfs(graph, visited, i, res);
        }
    }
}


class DFS : public Algorithm {
public:
    std::vector<int> findPath(const Matrix &graph, int start, int end) {
        std::vector<int> path;
        std::vector<bool> visited(graph.size(), false);
        dfs(graph, visited, 0, path);
        return path;
    }

    const char* getName() const { return "DFS"; }
};
