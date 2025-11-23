#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

struct RunResult {
    int runs;
    double cpu_time;
    double memory;
};

class ResultLogger {
private:
    std::string algorithm;
    int nodes;
    int edges;
    bool weighted;
    bool directed;
    std::vector<RunResult> results;

public:
    ResultLogger(std::string algo_name, int num_nodes, int num_edges, bool is_weighted, bool is_directed)
        : algorithm(algo_name), nodes(num_nodes), edges(num_edges), weighted(is_weighted), directed(is_directed) {}

    void add_run(int runs, double cpu_time, double memory) {
        results.push_back({runs, cpu_time, memory});
    }

    void save() const {
        fs::path dirPath(algorithm);

        try {
            if (!fs::exists(dirPath)) {
                fs::create_directories(dirPath);
            }
        } catch (const fs::filesystem_error& e) {
            std::cerr << "Error creating directory" << std::endl;
            return;
        }

        std::string fileName = "results " + std::to_string(nodes) + " " + std::to_string(edges) + ".json";
        fs::path fullPath = dirPath / fileName;

        std::ofstream outFile(fullPath);
        if (!outFile.is_open()) {
            std::cerr << "Error opening " << fullPath << "." << std::endl;
            return;
        }


        outFile << "{\n";

        outFile << "  \"algorithm\": \"" << algorithm << "\",\n";
        outFile << "  \"nodes\": " << nodes << ",\n";
        outFile << "  \"edges\": " << edges << ",\n";
        outFile << "  \"weighted\": \"" << (weighted ? "True" : "False") << "\",\n";
        outFile << "  \"directed\": \"" << (directed ? "True" : "False") << "\",\n";

        outFile << "  \"results\": [\n";

        for (size_t i = 0; i < results.size(); ++i) {
            outFile << "    {\n";
            outFile << "      \"runs\": " << results[i].runs << ",\n";
            outFile << "      \"cpu_time\": " << results[i].cpu_time << ",\n";
            outFile << "      \"memory\": " << results[i].memory << "\n";

            if (i < results.size() - 1) {
                outFile << "    },\n";
            } else {
                outFile << "    }\n";
            }
        }

        outFile << "  ]\n";
        outFile << "}\n";
        outFile.close();
    }
};
