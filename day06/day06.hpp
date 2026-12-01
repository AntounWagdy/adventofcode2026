#pragma once

#include <string>
#include <vector>

struct Day06Result {
    long long part1 = 0;
    int part2X = 0;
    int part2Y = 0;
};

Day06Result solve(const std::vector<std::string>& lines);
Day06Result solveFile(const std::string& inputPath);
