#pragma once

#include "../algorithm.hpp"
#include "../graphgen.hpp"
#include <limits>
#include <vector>

class BellmanFord : public Algorithm {
public:
    std::vector<int> findPath(const Matrix& graph, int start, int end) override {
        std::vector<int> dist(graph.size(), std::numeric_limits<int>::max());
        std::vector<int> prev(graph.size(), -1);

        dist[start] = 0;

        for (int i = 0; i < graph.size() - 1; i++) {
            for (int u = 0; u < graph.size(); u++) {
                if (dist[u] == std::numeric_limits<int>::max()) { continue; }
                for (int v = 0; v < graph.size(); v++) {
                    int alt = dist[u] + graph[u][v];
                    if (graph[u][v] != 0 && alt < dist[v]) {
                        dist[v] = alt;
                        prev[v] = u;
                    }
                }
            }
        }

        // Detect negative cycle
        for (int u = 0; u < graph.size(); u++) {
            if (dist[u] == std::numeric_limits<int>::max()) { continue; }
            for (int v = 0; v < graph.size(); v++) {
                if (graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                    return {};
                }
            }
        }

        if (dist[end] == std::numeric_limits<int>::max()) {
            return {};
        }

        // Reconstruct path
        // std::vector<int> path;
        // int curr = end;
        // while (curr != -1) {
        //     path.push_back(curr);
        //     curr = prev[curr];
        // }
        // std::reverse(path.begin(), path.end());
        // return path

        return prev;
    }

    const char* getName() const override { return "BellmanFord"; }
};
