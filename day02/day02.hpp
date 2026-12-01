#pragma once

#include <string>

struct Day02Result {
    long long part1 = 0;
    long long part2 = 0;
};

long long solvePart1(const std::string& program);
long long solvePart2(const std::string& program);
Day02Result solve(const std::string& program);
Day02Result solveFile(const std::string& inputPath);
