#pragma once

#include <string>
#include <vector>

struct Day01Result {
    long long part1 = 0;
    long long part2 = 0;
};

Day01Result solve(const std::vector<long long>& numbers);
Day01Result solveFile(const std::string& inputPath);
