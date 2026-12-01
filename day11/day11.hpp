#pragma once

#include <cstddef>
#include <string>
#include <vector>

using i128 = __int128_t;

struct Interval {
    i128 l = 0, r = 0;
};

struct Instruction {
    bool isAdd = false;
    i128 value = 0;

    bool hasCondition = false;
    char op = '\0';
    i128 threshold = 0;
};

struct Day11Result {
    std::size_t instructionCount = 0;
    i128 part1 = 0;
    i128 part2 = 0;
    std::size_t intervalCount = 0;
};

std::vector<Instruction> loadInput(const std::string& inputPath);
Day11Result solve(const std::vector<Instruction>& instructions);
Day11Result solveFile(const std::string& inputPath);
