#pragma once

#include <vector>
#include <random>
#include <numeric>
#include <algorithm>

using Matrix = std::vector<std::vector<int>>;

class GraphGenerator {
public:
    static Matrix generate(int nodes, int edges, bool weighted, bool directed) {
        Matrix graph(nodes, std::vector<int>(nodes, 0));
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> weight_dist(1, 1000);

        if (!directed) { edges /= 2; }

        // Connect the start and end
        std::vector<int> path_nodes(nodes);
        std::iota(path_nodes.begin(), path_nodes.end(), 0);
        std::shuffle(path_nodes.begin() + 1, path_nodes.end() - 1, gen);

        for (int i = 0; i < nodes - 1; i++) {
            int u = path_nodes[i];
            int v = path_nodes[i + 1];

            graph[u][v] = weighted ? weight_dist(gen) : 1;
            if (!directed) { graph[v][u] = graph[u][v]; }

            edges -= 1;
        }

        std::uniform_int_distribution<> node_dist(0, nodes - 1);

        // Generate the rest
        while (edges > 0) {
            int u = node_dist(gen);
            int v = node_dist(gen);

            if (u == v || graph[u][v]) { continue; }

            graph[u][v] = weighted ? weight_dist(gen) : 1;
            if (!directed) { graph[v][u] = graph[u][v]; }

            edges -= 1;
        }

        // for (const auto& g : graph) {
        //     for (const auto& e : g) {
        //         printf("%i ", e);
        //     }
        //     printf("\n");
        // }
        // printf("\n");

        return graph;
    }
};
