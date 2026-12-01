#include "day02.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

#include "../utils/io.hpp"

namespace
{
const std::string colors = "roygbv";
}

long long solvePart1(const std::string& program)
{
    int current = 0; // Starting at red
    long long part1 = 0;

    for (char instruction : program)
    {
        int target = colors.find(instruction);

        int distance = (target - current + 6) % 6;
        if (distance == 0)
            distance = 6;

        part1 += distance;
        current = target;
    }

    return part1;
}

long long solvePart2(const std::string& program)
{
    std::array<int, 6> remaining{};

    for (char instruction : program)
    {
        ++remaining[colors.find(instruction)];
    }

    int current = 0;
    long long part2 = 0;

    for (size_t i = 0; i < program.size(); ++i)
    {
        int bestColor = -1;
        int bestDistance = -1;

        for (int target = 0; target < 6; ++target)
        {
            if (remaining[target] == 0)
                continue;

            int distance = (target - current + 6) % 6;
            if (distance == 0)
                distance = 6;

            if (distance > bestDistance)
            {
                bestDistance = distance;
                bestColor = target;
            }
        }

        part2 += bestDistance;
        current = bestColor;
        --remaining[bestColor];
    }

    return part2;
}

Day02Result solve(const std::string& program)
{
    return {solvePart1(program), solvePart2(program)};
}

Day02Result solveFile(const std::string& inputPath)
{
    return solve(utils::readToken(inputPath));
}

#ifndef UNIT_TEST
int main(int argc, char** argv)
{
    std::string path = utils::inputPath(argc, argv);

    try
    {
        Day02Result result = solveFile(path);

        std::cout << "Part 1: " << result.part1 << '\n';
        std::cout << "Part 2: " << result.part2 << '\n';
    }
    catch (const std::exception&)
    {
        std::cerr << "Failed to read " << path << '\n';
        return 1;
    }

    return 0;
}
#endif
