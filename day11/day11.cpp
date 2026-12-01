#include "day11.hpp"

#include "../utils/io.hpp"

#include <algorithm>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ==========================================
// Utility: Parse and print __int128
// ==========================================

static i128 parse128(const string& s) {
    i128 result = 0;
    int sign = 1;
    size_t i = 0;

    if (s[0] == '-') {
        sign = -1;
        i = 1;
    }

    for (; i < s.size(); ++i)
        result = result * 10 + (s[i] - '0');

    return result * sign;
}

static string toString(i128 n) {
    if (n == 0)
        return "0";

    bool negative = n < 0;

    // Avoid negating the minimum signed value directly.
    __uint128_t value = negative
        ? -(__uint128_t)n
        : (__uint128_t)n;

    string result;

    while (value > 0) {
        result += char('0' + value % 10);
        value /= 10;
    }

    if (negative)
        result += '-';

    reverse(result.begin(), result.end());

    return result;
}

// ==========================================
// Parse input
// ==========================================

vector<Instruction> loadInput(const string& inputPath) {
    const regex pattern(
        R"(acc = (?:acc \+ (-?\d+)|(-?\d+) - acc)(?: if acc ([<>]) (-?\d+))?)"
    );

    vector<Instruction> instructions;

    for (const string& line : utils::readLines(inputPath)) {
        if (line.empty())
            continue;

        smatch match;

        if (!regex_match(line, match, pattern))
            throw runtime_error("Invalid instruction: " + line);

        bool isAdd = match[1].matched;

        i128 value = parse128(
            isAdd ? match[1].str() : match[2].str()
        );

        bool hasCondition = match[3].matched;

        char op = hasCondition
            ? match[3].str()[0]
            : '\0';

        i128 threshold = hasCondition
            ? parse128(match[4].str())
            : 0;

        instructions.push_back({
            isAdd,
            value,
            hasCondition,
            op,
            threshold
        });
    }

    return instructions;
}

// ==========================================
// PART 1: Forward execution
// ==========================================

static i128 solvePart1(const vector<Instruction>& instructions) {
    i128 acc = 2026;

    for (const auto& ins : instructions) {
        // Check condition before execution.
        if (ins.hasCondition) {
            if (ins.op == '<' && !(acc < ins.threshold))
                continue;

            if (ins.op == '>' && !(acc > ins.threshold))
                continue;
        }

        if (ins.isAdd)
            acc += ins.value;
        else
            acc = ins.value - acc;
    }

    return acc;
}

// ==========================================
// PART 2: Interval operations
// ==========================================

static vector<Interval> normalize(vector<Interval> intervals) {
    sort(intervals.begin(), intervals.end(),
         [](const Interval& a, const Interval& b) {
             if (a.l != b.l)
                 return a.l < b.l;
             return a.r < b.r;
         });

    vector<Interval> result;

    for (const auto& current : intervals) {
        if (!result.empty() &&
            current.l <= result.back().r + 1) {
            result.back().r = max(result.back().r, current.r);
        } else {
            result.push_back(current);
        }
    }

    return result;
}

// Intersect intervals with [lo, hi].
// The boolean flags represent unbounded sides.
static vector<Interval> intersect(
    const vector<Interval>& intervals,
    bool hasLo, i128 lo,
    bool hasHi, i128 hi
) {
    vector<Interval> result;

    for (const auto& interval : intervals) {
        i128 a = interval.l;
        i128 b = interval.r;

        if (hasLo)
            a = max(a, lo);

        if (hasHi)
            b = min(b, hi);

        if (a <= b)
            result.push_back({a, b});
    }

    return result;
}

// ==========================================
// PART 2: Reverse execution
// ==========================================

static pair<i128, vector<Interval>> solvePart2(
    const vector<Instruction>& instructions
) {
    // Initially, the desired final value is exactly 2026.
    vector<Interval> targets = {{2026, 2026}};

    // Process instructions backwards.
    for (int i = static_cast<int>(instructions.size()) - 1; i >= 0; --i) {
        const auto& ins = instructions[i];

        vector<Interval> transformed;

        // Reverse the operation.
        for (const auto& interval : targets) {
            i128 a, b;

            if (ins.isAdd) {
                // Forward: y = x + value
                // Reverse: x = y - value
                a = interval.l - ins.value;
                b = interval.r - ins.value;
            } else {
                // Forward: y = value - x
                // Reverse: x = value - y
                a = ins.value - interval.r;
                b = ins.value - interval.l;
            }

            transformed.push_back({a, b});
        }

        // Unconditional instruction.
        if (!ins.hasCondition) {
            targets = normalize(transformed);
            continue;
        }

        vector<Interval> executed;
        vector<Interval> skipped;

        i128 t = ins.threshold;

        if (ins.op == '<') {
            // Instruction executes when input < threshold.
            executed = intersect(transformed, false, 0, true, t - 1);

            // Instruction is skipped when input >= threshold.
            skipped = intersect(targets, true, t, false, 0);
        } else {
            // Instruction executes when input > threshold.
            executed = intersect(transformed, true, t + 1, false, 0);

            // Instruction is skipped when input <= threshold.
            skipped = intersect(targets, false, 0, true, t);
        }

        // Merge both possible paths.
        executed.insert(executed.end(), skipped.begin(), skipped.end());

        targets = normalize(executed);
    }

    // Count all integer values in all intervals.
    i128 answer = 0;

    for (const auto& interval : targets)
        answer += interval.r - interval.l + 1;

    return {answer, targets};
}

// ==========================================
// Solve
// ==========================================

Day11Result solve(const vector<Instruction>& instructions) {
    i128 part1 = solvePart1(instructions);

    auto [part2, intervals] = solvePart2(instructions);

    return {
        instructions.size(),
        part1,
        part2,
        intervals.size()
    };
}

Day11Result solveFile(const string& inputPath) {
    return solve(loadInput(inputPath));
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    try {
        Day11Result result = solveFile(utils::inputPath(argc, argv));

        cout << "====================================\n";
        cout << "Instructions: " << result.instructionCount << '\n';
        cout << "====================================\n";

        cout << "Part 1 answer: "
             << toString(result.part1) << '\n';

        cout << "Part 2 answer: "
             << toString(result.part2) << '\n';

        cout << "Part 2 intervals: "
             << result.intervalCount << '\n';

        cout << "====================================\n";
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
#endif
