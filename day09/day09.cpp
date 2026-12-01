// AoC 2026 Day 9: Peaceful Parlor
// g++ -std=c++17 -O2 day09.cpp -o day09 && ./day09 input.txt
#include "day09.hpp"

#include "../utils/io.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr int U = 1, R = 2, D = 4, L = 8;
const std::string kShapes = "|-F7LJ";
constexpr std::array<int, 6> kMask{U | D, L | R, D | R, D | L, U | R, U | L};
constexpr std::array<long long, 6> kCost{2, 3, 5, 7, 11, 13};

struct Board {
    int h = 0, w = 0, edges = 0;
    std::vector<char> tile;
    std::vector<std::array<int, 4>> link;  // edge variable per direction, 0 = none
    std::vector<std::array<int, 2>> ends;  // the two cells of each edge

    explicit Board(const std::vector<std::string>& g)
        : h(g.size()), w(g[0].size()), link(h * w), ends(1) {
        for (const auto& row : g) tile.insert(tile.end(), row.begin(), row.end());
        for (int p = 0; p < h * w; ++p) {
            if (tile[p] == '#') continue;
            if (p % w + 1 < w && tile[p + 1] != '#') join(p, p + 1, 1);
            if (p + w < h * w && tile[p + w] != '#') join(p, p + w, 2);
        }
    }
    void join(int p, int q, int dir) {  // dir: 1 = right, 2 = down
        link[p][dir] = link[q][(dir + 2) % 4] = ++edges;
        ends.push_back({p, q});
    }
    long long price(int p, int shape) const {
        return kCost[shape] * (1 + p / w + 1000LL * (p % w));
    }
};

long long part1(const Board& b) {
    std::vector<int> dom(b.h * b.w);  // bit i set = shape i still possible
    std::vector<int> todo;
    for (int p = 0; p < b.h * b.w; ++p) {
        if (b.tile[p] == '#') continue;
        const auto s = kShapes.find(b.tile[p]);
        dom[p] = s == std::string::npos ? 63 : 1 << s;
        todo.push_back(p);
    }
    const std::array<int, 4> step{-b.w, 1, b.w, -1};
    while (!todo.empty()) {
        const int p = todo.back();
        todo.pop_back();
        int keep = dom[p];
        for (int d = 0; d < 4; ++d) {
            bool yes = false, no = !b.link[p][d];
            if (b.link[p][d])
                for (int s = 0; s < 6; ++s)
                    if (dom[p + step[d]] >> s & 1)
                        (kMask[s] >> ((d + 2) % 4) & 1 ? yes : no) = true;
            for (int s = 0; s < 6; ++s)
                if (!(kMask[s] >> d & 1 ? yes : no)) keep &= ~(1 << s);
        }
        if (keep == dom[p]) continue;
        if (!keep) { std::cerr << "contradiction in input\n"; std::exit(1); }
        dom[p] = keep;
        for (int d = 0; d < 4; ++d)
            if (b.link[p][d]) todo.push_back(p + step[d]);
    }
    long long total = 0;
    for (int p = 0; p < b.h * b.w; ++p)
        for (int s = 0; s < 6; ++s)
            if (dom[p] == 1 << s) total += b.price(p, s);
    return total;
}

// Part 2: decide which links are used. Every cell needs exactly two, and no
// loop may close before it contains every cell.
struct State {
    std::vector<signed char> link;  // per edge: 0 unknown, 1 used, -1 unused
    std::vector<int> mate;          // for a path end: the cell at the other end
    int used = 0;
};

struct Search {
    const Board& b;
    int cells = 0;
    std::vector<std::pair<int, int>> queue{};  // pending (edge, value)

    int degree(const State& s, int p, int value) const {
        int n = 0;
        for (int e : b.link[p])
            if (e && s.link[e] == value) ++n;
        return n;
    }

    // Force the remaining links of a cell when only one choice is left.
    bool check(const State& s, int p) {
        int total = 0;
        for (int e : b.link[p]) total += e != 0;
        const int on = degree(s, p, 1), off = degree(s, p, -1);
        if (on > 2 || total - off < 2) return false;
        const int force = on == 2 ? -1 : total - off == 2 ? 1 : 0;
        if (force)
            for (int e : b.link[p])
                if (e && !s.link[e]) queue.push_back({e, force});
        return true;
    }

    // Apply all pending decisions and their consequences.
    bool propagate(State& s) {
        while (!queue.empty()) {
            const auto [e, value] = queue.back();
            queue.pop_back();
            if (s.link[e] == value) continue;
            if (s.link[e]) return false;
            const int p = b.ends[e][0], q = b.ends[e][1];
            if (value == 1) {
                if (degree(s, p, 1) > 1 || degree(s, q, 1) > 1) return false;
                const int a = degree(s, p, 1) ? s.mate[p] : p;
                const int z = degree(s, q, 1) ? s.mate[q] : q;
                if (a == q && s.used + 1 != cells) return false;  // early loop
                s.mate[a] = z;
                s.mate[z] = a;
                ++s.used;
                // Do not let the two ends of this path join too soon.
                if (s.used + 1 < cells)
                    for (int f : b.link[a])
                        if (f && f != e && !s.link[f] &&
                            (b.ends[f][0] == z || b.ends[f][1] == z))
                            queue.push_back({f, -1});
            }
            s.link[e] = value;
            if (!check(s, p) || !check(s, q)) return false;
        }
        return true;
    }

    bool assume(State& s, int e, int value) {
        queue.assign(1, {e, value});
        return propagate(s);
    }

    // Try each unknown link both ways; a contradiction forces the other way.
    bool probe(State& s) {
        for (bool changed = true; changed;) {
            changed = false;
            for (int e = 1; e <= b.edges; ++e) {
                if (s.link[e]) continue;
                for (int value : {1, -1}) {
                    State trial = s;
                    if (assume(trial, e, value)) continue;
                    if (!assume(s, e, -value)) return false;
                    changed = true;
                    break;
                }
            }
        }
        return true;
    }

    bool solve(State& s) {
        if (!probe(s)) return false;
        for (int e = 1; e <= b.edges; ++e) {
            if (s.link[e]) continue;
            for (int value : {1, -1}) {
                State next = s;
                if (assume(next, e, value) && solve(next)) {
                    s = std::move(next);
                    return true;
                }
            }
            return false;
        }
        return s.used == cells;
    }
};

long long part2(const Board& b) {
    Search search{b};
    State s{std::vector<signed char>(b.edges + 1), std::vector<int>(b.h * b.w)};
    for (int p = 0; p < b.h * b.w; ++p) {
        if (b.tile[p] == '#') continue;
        ++search.cells;
        const auto shape = kShapes.find(b.tile[p]);
        if (shape == std::string::npos) continue;
        for (int d = 0; d < 4; ++d) {
            const bool want = kMask[shape] >> d & 1;
            if (b.link[p][d]) search.queue.push_back({b.link[p][d], want ? 1 : -1});
            else if (want) return -1;
        }
    }
    for (int p = 0; p < b.h * b.w; ++p)
        if (b.tile[p] != '#' && !search.check(s, p)) return -1;
    if (!search.propagate(s) || !search.solve(s)) return -1;

    long long total = 0;
    for (int p = 0; p < b.h * b.w; ++p) {
        if (b.tile[p] == '#') continue;
        int mask = 0;
        for (int d = 0; d < 4; ++d)
            if (b.link[p][d] && s.link[b.link[p][d]] == 1) mask |= 1 << d;
        for (int k = 0; k < 6; ++k)
            if (kMask[k] == mask) total += b.price(p, k);
    }
    return total;
}

std::vector<std::string> loadGrid(const std::string& inputPath) {
    return utils::readTokens(inputPath);
}

long long solvePart1(const std::vector<std::string>& grid) {
    const Board board(grid);
    return part1(board);
}

long long solvePart2(const std::vector<std::string>& grid) {
    const Board board(grid);
    return part2(board);
}

Day09Result solveFile(const std::string& inputPath) {
    const Board board(loadGrid(inputPath));
    return {part1(board), part2(board)};
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    std::string path = utils::inputPath(argc, argv);
    std::vector<std::string> grid;

    try {
        auto in = utils::openInput(path);
        grid = utils::readTokens(in);
    } catch (const std::exception&) {
        std::cerr << "cannot read input\n";
        return 1;
    }

    if (grid.empty()) { std::cerr << "cannot read input\n"; return 1; }
    for (const auto& row : grid)
        if (row.size() != grid[0].size()) { std::cerr << "ragged input\n"; return 1; }

    const Board board(grid);
    std::cout << "Part 1: " << part1(board) << '\n';
    std::cout << "Part 2: " << part2(board) << '\n';
}
#endif