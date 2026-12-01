#pragma once

#include <string>
#include <vector>

struct Day03Result {
    long long part1 = 0;
    long long part2 = 0;
};

Day03Result solveGrid(const std::vector<std::string>& grid);
Day03Result solveFile(const std::string& inputPath);
