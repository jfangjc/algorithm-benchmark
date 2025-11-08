#pragma once

#include <vector>
#include <algorithm>

class reconstructPath {
    public:
        static std::vector<int> reconstruct(const std::vector<int>& cameFrom, int current) {
            std::vector<int> path;
            while (current != -1) {
                path.push_back(current);
                current = cameFrom.at(current);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }
};
