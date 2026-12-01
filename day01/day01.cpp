#include "day01.hpp"

#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

#include "../utils/io.hpp"

namespace
{
long long product(const std::vector<std::pair<long long, int>>& items,
                  int start, int end)
{
    long long result = 1;

    for (int i = start; i < end; ++i)
        result *= items[i].first;

    return result;
}
}

Day01Result solve(const std::vector<long long>& numbers)
{
    std::unordered_map<long long, int> freq;
    for (long long n : numbers)
        ++freq[n];

    std::vector<std::pair<long long, int>> items(freq.begin(), freq.end());
    std::sort(items.begin(), items.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });

    const int count = std::min(3, static_cast<int>(items.size()));

    return {
        product(items, static_cast<int>(items.size()) - count,
                static_cast<int>(items.size())),
        product(items, 0, count)
    };
}

Day01Result solveFile(const std::string& inputPath)
{
    return solve(utils::readNumbers<long long>(inputPath));
}

#ifndef UNIT_TEST
int main(int argc, char** argv)
{
    std::string path = utils::inputPath(argc, argv);
    Day01Result result = solveFile(path);

    std::cout << "Lowest Product: " << result.part2 << '\n';
    std::cout << "Highest Product: " << result.part1 << '\n';
}
#endif
