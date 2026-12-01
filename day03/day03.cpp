#include "day03.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "../utils/grid.hpp"
#include "../utils/io.hpp"

using namespace std;

using Point = utils::Point;
using PointHash = utils::PointHash;

Day03Result solveGrid(const vector<string>& grid)
{
    const int rows = grid.size();
    const int cols = grid[0].size();

    unordered_set<Point, PointHash> trees;

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            if (grid[r][c] == '#')
                trees.emplace(r, c);
        }
    }

    // -------------------------
    // Part 1: Grid-aligned squares
    // -------------------------

    long long part1 = 0;

    for (const auto& [r, c] : trees)
    {
        for (int d = 1;
             r + d < rows && c + d < cols;
             ++d)
        {
            if (trees.count({r, c + d}) &&
                trees.count({r + d, c}) &&
                trees.count({r + d, c + d}))
            {
                ++part1;
            }
        }
    }

    // -------------------------
    // Part 2: All rotated squares
    // -------------------------

    long long configurations = 0;

    const int limit = max(rows, cols);

    for (const auto& [r, c] : trees)
    {
        for (int dr = -limit; dr <= limit; ++dr)
        {
            for (int dc = -limit; dc <= limit; ++dc)
            {
                if (dr == 0 && dc == 0)
                    continue;

                // Four corners of the square
                Point A = {r, c};
                Point B = {r + dr, c + dc};
                Point C = {r + dr - dc, c + dc + dr};
                Point D = {r - dc, c + dr};

                if (trees.count(B) &&
                    trees.count(C) &&
                    trees.count(D))
                {
                    ++configurations;
                }
            }
        }
    }

    // Each square is counted four times
    long long part2 = configurations / 4;

    return {part1, part2};
}

Day03Result solveFile(const string& inputPath)
{
    return solveGrid(utils::readNonEmptyLines(inputPath));
}

#ifndef UNIT_TEST
int main(int argc, char** argv)
{
    string path = utils::inputPath(argc, argv);

    try
    {
        auto file = utils::openInput(path);
        Day03Result result = solveGrid(utils::readNonEmptyLines(file));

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
