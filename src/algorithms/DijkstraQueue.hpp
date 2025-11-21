#pragma once

#include "../algorithm.hpp"
#include "../graphgen.hpp"
#include <limits>
#include <vector>
#include <queue>

class DijkstraQueue : public Algorithm {
public:
    std::vector<int> findPath(const Matrix &graph, int start, int end) override {
        std::vector<int> dist(graph.size(), std::numeric_limits<int>::max());
        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
        std::vector<int> path;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            path.push_back(u);

            if (d > dist[u]) { continue; }
            if (u == end) { return path; }

            for (int v = 0; v < graph.size(); ++v) {
                int alt = dist[u] + graph[u][v];
                if (graph[u][v] != 0 && alt < dist[v]) {
                    dist[v] = alt;
                    pq.push({alt, v});
                }
            }
        }

        return {};
    }

    const char *getName() const override { return "Dijkstra (Priority Queue)"; }
};
