#pragma once

#include "../algorithm.hpp"
#include "../graphgen.hpp"
#include <limits>
#include <vector>

class FloydWarshall : public Algorithm {
public:
    std::vector<int> findPath(const Matrix& graph, int start, int end) override {
        std::vector<std::vector<int>> dist(graph.size(), std::vector<int>(graph.size(), std::numeric_limits<int>::max()));
        std::vector<std::vector<int>> prev(graph.size(), std::vector<int>(graph.size(), std::numeric_limits<int>::max()));

        for (int u = 0; u < graph.size(); u++) {
            for (int v = 0; v < graph.size(); v++) {
                if (graph[u][v] == 0) {
                    dist[u][v] = (std::numeric_limits<int>::max() / 2);
                }
                else {
                    dist[u][v] = graph[u][v];
                    prev[u][v] = u;
                }
            }
        }

        for (int v = 0; v < graph.size(); v++) {
            dist[v][v] = 0;
            prev[v][v] = v;
        }

        for (int k = 0; k < graph.size(); k++) {
            for (int i = 0; i < graph.size(); i++) {
                for (int j = 0; j < graph.size(); j++) {
                    if (dist[i][j] > dist[i][k] + dist[k][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        prev[i][j] = prev[k][j];
                    }
                }
            }
        }

        // Reconstruct path
        // std::vector<int> path;
        // int v = start;
        // path.push_back(v);
        // while (v != end) {
        //     v = prev[end][v];
        //     path.push_back(v);
        //     if (path.size() > prev.size() + 1) {
        //          return {};
        //     }
        // }
        // return path;

        return prev[end];
    }

    const char* getName() const override { return "FloydWarshall"; }
};
