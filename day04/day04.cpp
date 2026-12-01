#include "day04.hpp"

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

#include "../utils/io.hpp"

using namespace std;

int minimumInstructions(const string& barcode)
{
    int n = barcode.size();

    for (int len = 1; len <= n; ++len)
    {
        vector<char> pattern(len, '?');
        bool valid = true;

        for (int i = 0; i < n; ++i)
        {
            char color = barcode[i];

            if (color == '?')
                continue;

            int pos = i % len;

            if (pattern[pos] == '?')
                pattern[pos] = color;
            else if (pattern[pos] != color)
            {
                valid = false;
                break;
            }
        }

        if (valid)
            return len;
    }

    return n;
}

Day04Result solveLines(const vector<string>& lines)
{
    long long part1 = 0;
    string giantBarcode;

    for (const auto& line : lines)
    {
        // Part 1: Each line is a separate barcode
        if (!line.empty())
            part1 += minimumInstructions(line);

        // Part 2: Concatenate all lines
        for (char c : line)
        {
            if (!isspace(static_cast<unsigned char>(c)))
                giantBarcode += c;
        }
    }

    // Part 2: One giant barcode
    long long part2 = minimumInstructions(giantBarcode);

    return {part1, part2};
}

Day04Result solveFile(const string& inputPath)
{
    return solveLines(utils::readLines(inputPath));
}

#ifndef UNIT_TEST
int main(int argc, char** argv)
{
    string path = utils::inputPath(argc, argv);

    try
    {
        auto file = utils::openInput(path);
        Day04Result result = solveLines(utils::readLines(file));

        cout << "Part 1: " << result.part1 << '\n';
        cout << "Part 2: " << result.part2 << '\n';
    }
    catch (const std::exception& e)
    {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
#endif
