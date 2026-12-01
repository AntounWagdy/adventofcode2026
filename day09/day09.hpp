#pragma once

#include <string>
#include <vector>

struct Day09Result {
    long long part1 = 0;
    long long part2 = 0;
};

std::vector<std::string> loadGrid(const std::string& inputPath);
long long solvePart1(const std::vector<std::string>& grid);
long long solvePart2(const std::vector<std::string>& grid);
Day09Result solveFile(const std::string& inputPath);
