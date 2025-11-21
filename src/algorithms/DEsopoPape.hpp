#pragma once

#include "../algorithm.hpp"
#include "../graphgen.hpp"
#include <vector>
#include <deque>

class DEsopoPape : public Algorithm {
public:
    std::vector<int> findPath(const Matrix& graph, int start, int end) override {
        std::vector<int> dist(graph.size(), std::numeric_limits<int>::max() / 2);
        std::vector<int> state(graph.size(), 2);
        std::deque<int> q;
        std::vector<int> path;

        dist[start] = 0;
        state[start] = 1;
        q.push_back(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop_front();

            state[u] = 0;
            path.push_back(u);

            if (u == end) { return path; }

            for (int v = 0; v < graph.size(); v++) {
                int alt = dist[u] + graph[u][v];
                if (graph[u][v] != 0 && alt < dist[v]) {
                    dist[v] = alt;
                    if (state[v] == 2) {
                        state[v] = 1;
                        q.push_back(v);
                    }
                    else if (state[v] == 0) {
                        state[v] = 1;
                        q.push_front(v);;
                    }
                }
            }
        }

        return {};
    }

    const char* getName() const override { return "DEsopoPape"; }
};
