#pragma once

#include <iostream>
#include <memory>
#include <vector>
#include "algorithm.hpp"
#include "algorithms/BellmanFord.hpp"
#include "algorithms/DEsopoPape.hpp"
#include "algorithms/FloydWarshall.hpp"
#include "benchmark.hpp"
#include "algorithms/BFS.hpp"
#include "algorithms/DFS.hpp"
#include "algorithms/DijkstraArray.hpp"
#include "algorithms/DijkstraQueue.hpp"

class cli {
public:
    static void run() {
        long nodes;
        double ratio;
        int choice;
        bool weighted, directed;

        std::cout << "Max number of nodes (Please be power of 10): ";
        std::cin >> nodes;
        std::cout << "Nodes edges ratio (|E| = |V| * |V| * ratio): ";
        std::cin >> ratio;
        std::cout << "Weighted?: ";
        std::cin >> weighted;
        std::cout << "Directed?: ";
        std::cin >> directed;

        std::vector<std::shared_ptr<Algorithm>> algorithms = {
            std::make_shared<BFS>(),
            std::make_shared<DFS>(),
            std::make_shared<DijstraArray>(),
            std::make_shared<DijstraQueue>(),
            std::make_shared<BellmanFord>(),
            std::make_shared<FloydWarshall>(),
            std::make_shared<DEsopoPape>()
        };

        for (int i = 0; i < algorithms.size(); i++) {
            std::cout << i << ". " << algorithms[i]->getName() << "\n";
        }
        std::cout << "Select an algorithm to benchmark: ";
        std::cin >> choice;

        Benchmark::start(algorithms[choice], nodes, ratio, weighted, directed);
    }
};
