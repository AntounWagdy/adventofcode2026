#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <numeric>

int main()
{
    std::ifstream file("input.txt");

    std::unordered_map<long long, int> freq;
    for (long long n; file >> n;)
        ++freq[n];

    std::vector<std::pair<long long, int>> items(freq.begin(), freq.end());

    std::sort(items.begin(), items.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });

    auto product = [&](int start, int end)
    {
        long long result = 1;

        for (int i = start; i < end; ++i)
            result *= items[i].first;

        return result;
    };

    const int count = std::min(3, static_cast<int>(items.size()));

    std::cout << "Lowest Product: "
              << product(0, count) << '\n';

    std::cout << "Highest Product: "
              << product(items.size() - count, items.size()) << '\n';
}