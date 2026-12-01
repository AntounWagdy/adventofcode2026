#include "day08.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

#include "../utils/io.hpp"
#include "../utils/string.hpp"

using namespace std;

using ull = unsigned long long;

namespace
{
// Find the character at a 1-based position
char charAt(const string& seed, ull p) {
    ull size = seed.size();

    while (p > size) {
        // Find the step that generated position p
        ull lo = 1, hi = 2;

        while (size + hi * (hi + 1) / 2 < p) {
            hi *= 2;
        }

        // Binary search for the step number
        while (lo < hi) {
            ull mid = lo + (hi - lo) / 2;

            if (size + mid * (mid + 1) / 2 >= p)
                hi = mid;
            else
                lo = mid + 1;
        }

        ull n = lo;

        // Length before step n
        ull previousLength =
            size + (n - 1) * n / 2;

        // Map position back to its original position
        p = 2 * n - (p - previousLength);
    }

    return seed[p - 1];
}

// Generate the password
string solve(const string& seed, ull start, ull length) {
    string password;

    for (ull p = start; p < start + length; ++p) {
        password += charAt(seed, p);
    }

    return password;
}
}

Day08Result solveFile(const string& inputPath) {
    string seed;
    ull start = 0;
    ull length = 0;

    for (const string& rawLine : utils::readLines(inputPath)) {
        string line = utils::trim(rawLine);

        if (line.rfind("Seed:", 0) == 0) {
            seed = utils::trim(line.substr(5));
        } else if (line.rfind("Password start:", 0) == 0) {
            start = stoull(utils::trim(line.substr(15)));
        } else if (line.rfind("Password length:", 0) == 0) {
            length = stoull(utils::trim(line.substr(16)));
        }
    }

    // Part One
    ull startPart1 = start;

    // Part Two
    ull startPart2 = start + 100000000000000ULL;

    return {
        solve(seed, startPart1, length),
        solve(seed, startPart2, length)
    };
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    string path = utils::inputPath(argc, argv);

    try {
        Day08Result result = solveFile(path);

        cout << "Part One: " << result.part1 << endl;
        cout << "Part Two: " << result.part2 << endl;
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
#endif
