#pragma once

#include <cstdint>
#include <string>

struct Day05Result {
    std::uint64_t part1 = 0;
    std::uint64_t part2 = 0;
};

std::uint64_t solvePart1(const std::string& inputPath);
std::uint64_t solvePart2(const std::string& inputPath);
Day05Result solveFile(const std::string& inputPath);
