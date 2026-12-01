#pragma once

#include <istream>
#include <string>
#include <utility>
#include <vector>

struct Day10Result {
    std::vector<std::pair<int, int>> regions;
    long long part1 = 1;
    long long part2 = 1;
};

std::vector<std::vector<std::string>> parseRegions(std::istream& input);
Day10Result solve(const std::vector<std::vector<std::string>>& regions);
Day10Result solveFile(const std::string& inputPath);
