#pragma once

#include "../algorithm.hpp"
#include "../graphgen.hpp"
#include <queue>
#include <vector>

class BFS : public Algorithm {
public:
    std::vector<int> findPath(const Matrix& graph, int start, int end) override {
        std::vector<int> path;
        std::queue<int> queue;
        std::vector<bool> visited(graph.size(), false);

        visited[start] = true;
        queue.push(start);
        while (!queue.empty()) {
            int curr = queue.front();
            queue.pop();

            if (curr == end) {
                return path;
            }

            path.push_back(curr);
            for (size_t i = 0; i < graph.size(); i++) {
                if (!visited[i] && graph[curr][i]) {
                    visited[i] = true;
                    queue.push(i);
                }
            }
        }
        return {};
    }

    const char* getName() const override { return "BFS"; }
};
