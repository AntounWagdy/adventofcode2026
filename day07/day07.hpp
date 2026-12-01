#pragma once

#include <istream>
#include <string>

struct Day07Location {
    bool determined = false;
    long long x = 0;
    long long y = 0;
};

struct Day07Result {
    Day07Location part1;
    Day07Location part2;
};

Day07Result solve(std::istream& input);
Day07Result solveFile(const std::string& inputPath);
