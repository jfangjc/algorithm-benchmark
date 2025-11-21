#pragma once

#include "../algorithm.hpp"
#include "../graphgen.hpp"

#include <limits>
#include <vector>

class DijkstraArray : public Algorithm {
private:
public:
    std::vector<int> findPath(const Matrix &graph, int start, int end) override {
        std::vector<int> dist(graph.size(), std::numeric_limits<int>::max());
        std::vector<int> a;
        std::vector<int> path;

        dist[start] = 0;
        for (int i = 0; i < graph.size(); i++) {
            a.push_back(i);
        }

        while (!a.empty()) {
            int min = std::numeric_limits<int>::max(), u;
            for (int i = 0; i < graph.size(); i++) {
                if (a[i] != -1 && dist[a[i]] < min) {
                    min = dist[a[i]];
                    u = i;
                }
            }
            a[u] = -1;
            path.push_back(u);

            if (u == end) { return path; }

            for (int v = 0; v < graph.size(); v++) {
                int alt = dist[u] + graph[u][v];
                if (alt < dist[v] && graph[u][v] != 0) {
                    dist[v] = alt;
                }
            }
        }
        return {};
    }

    const char *getName() const override { return "Dijkstra (Array)"; }
};
