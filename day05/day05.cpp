#include "day05.hpp"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

#include "../utils/io.hpp"

using u64 = std::uint64_t;

namespace
{
struct Button {
    enum Type { Append, Mul, Div, Replace, Oct, Bksp } type;
    std::string a, b;  // text operands
    u64 n = 0;         // numeric operand for Mul / Div

    static Button parse(const std::string& s) {
        if (s == "oct")  return {Oct, "", "", 0};
        if (s == "bksp") return {Bksp, "", "", 0};
        if (s[0] == '*') return {Mul, "", "", std::stoull(s.substr(1))};
        if (s[0] == '/') return {Div, "", "", std::stoull(s.substr(1))};
        if (auto p = s.find("->"); p != std::string::npos)
            return {Replace, s.substr(0, p), s.substr(p + 2), 0};
        return {Append, s, "", 0};
    }

    u64 press(u64 v) const {
        switch (type) {
            case Append:
                return std::stoull(v == 0 ? a : std::to_string(v) + a);
            case Mul:  return v * n;
            case Div:  return v / n;
            case Bksp: return v / 10;
            case Replace: {
                std::string s = std::to_string(v);
                for (auto p = s.find(a); p != std::string::npos; p = s.find(a, p + b.size()))
                    s.replace(p, a.size(), b);
                return std::stoull(s);
            }
            case Oct: {
                u64 result = 0, place = 1;
                for (; v > 0; v /= 8, place *= 10) result += (v % 8) * place;
                return result;
            }
        }
        return v;
    }
};

// Level-by-level BFS from 0. Results above `limit` are ignored (button does nothing).
u64 solve(const std::vector<Button>& buttons, int maxPresses, u64 limit) {
    std::unordered_set<u64> seen{0};
    std::vector<u64> frontier{0};

    for (int depth = 0; depth < maxPresses && !frontier.empty(); ++depth) {
        std::vector<u64> next;
        for (u64 v : frontier)
            for (const auto& button : buttons) {
                u64 r = button.press(v);
                if (r <= limit && seen.insert(r).second) next.push_back(r);
            }
        frontier = std::move(next);
    }
    return std::accumulate(seen.begin(), seen.end(), u64{0});
}

std::vector<Button> parseButtons(std::istream& in) {
    std::vector<Button> buttons;
    for (std::string token; in >> token;) {
        if (token.front() == '[') token.erase(0, 1);
        if (!token.empty() && token.back() == ']') token.pop_back();
        if (!token.empty()) buttons.push_back(Button::parse(token));
    }
    return buttons;
}

u64 solveWith(const std::string& path, int maxPresses, u64 limit) {
    auto in = utils::openInput(path);
    return solve(parseButtons(in), maxPresses, limit);
}
}

std::uint64_t solvePart1(const std::string& inputPath)
{
    return solveWith(inputPath, 3, UINT64_MAX);
}

std::uint64_t solvePart2(const std::string& inputPath)
{
    // At most 10000 distinct values, so this depth never cuts the search short.
    return solveWith(inputPath, 10000, 9999);
}

Day05Result solveFile(const std::string& inputPath)
{
    auto in = utils::openInput(inputPath);
    auto buttons = parseButtons(in);

    return {
        solve(buttons, 3, UINT64_MAX),
        solve(buttons, 10000, 9999)
    };
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    std::string path = utils::inputPath(argc, argv);

    try {
        Day05Result result = solveFile(path);

        std::cout << "Part 1: " << result.part1 << '\n';
        std::cout << "Part 2: " << result.part2 << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
#endif
