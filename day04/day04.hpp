#pragma once

#include <string>
#include <vector>

struct Day04Result {
    long long part1 = 0;
    long long part2 = 0;
};

int minimumInstructions(const std::string& barcode);
Day04Result solveLines(const std::vector<std::string>& lines);
Day04Result solveFile(const std::string& inputPath);
