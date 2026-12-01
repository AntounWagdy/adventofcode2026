#include "day07.hpp"

#include "../utils/io.hpp"

#include <bits/stdc++.h>
using namespace std;

namespace
{
struct Equation {
    vector<pair<int, int>> terms;
    long double x = 0, y = 0;
};

struct System {
    map<string, int> ids;
    vector<Equation> equations;
};

struct ReducedSystem {
    vector<vector<long double>> a;
    vector<int> pivotRow;
    int n = 0;
};

System parseEquations(istream& file) {
    System system;

    auto id = [&](const string& name) {
        if (!system.ids.count(name))
            system.ids[name] = system.ids.size();
        return system.ids[name];
    };

    string line;
    regex absolute(R"((\w+) is at (-?\d+),(-?\d+))");
    regex offset(R"((\w+) is ([+-]\d+),([+-]\d+) from (\w+))");
    regex between(R"((\w+) is between (\w+) and (\w+))");

    while (getline(file, line)) {
        smatch m;
        Equation e;

        if (regex_search(line, m, absolute)) {
            e.terms = {{id(m[1]), 1}};
            e.x = stold(m[2]);
            e.y = stold(m[3]);
        }
        else if (regex_search(line, m, offset)) {
            e.terms = {
                {id(m[1]), 1},
                {id(m[4]), -1}
            };
            e.x = stold(m[2]);
            e.y = stold(m[3]);
        }
        else if (regex_search(line, m, between)) {
            e.terms = {
                {id(m[1]), 2},
                {id(m[2]), -1},
                {id(m[3]), -1}
            };
        }
        else {
            continue;
        }

        system.equations.push_back(e);
    }

    return system;
}

ReducedSystem reduceSystem(const vector<Equation>& equations, int n) {
    // Each row contains:
    // n coefficients, followed by X and Y right-hand sides.
    vector<vector<long double>> a(
        equations.size(), vector<long double>(n + 2, 0)
    );

    for (int i = 0; i < (int)equations.size(); ++i) {
        for (auto [v, c] : equations[i].terms)
            a[i][v] += c;

        a[i][n] = equations[i].x;
        a[i][n + 1] = equations[i].y;
    }

    int rows = a.size();
    vector<int> pivotRow(n, -1);

    const long double EPS = 1e-10;
    int r = 0;

    // Gauss-Jordan elimination.
    for (int c = 0; c < n && r < rows; ++c) {
        int best = r;

        for (int i = r + 1; i < rows; ++i)
            if (abs(a[i][c]) > abs(a[best][c]))
                best = i;

        if (abs(a[best][c]) < EPS)
            continue;

        swap(a[r], a[best]);

        long double divisor = a[r][c];

        for (int j = c; j < n + 2; ++j)
            a[r][j] /= divisor;

        for (int i = 0; i < rows; ++i) {
            if (i == r) continue;

            long double factor = a[i][c];
            if (abs(factor) < EPS) continue;

            for (int j = c; j < n + 2; ++j)
                a[i][j] -= factor * a[r][j];
        }

        pivotRow[c] = r++;
    }

    return {move(a), move(pivotRow), n};
}

Day07Location answerFor(const ReducedSystem& system, int target) {
    int p = system.pivotRow[target];

    if (p == -1)
        return {false, 0, 0};

    // A target is uniquely determined only if its
    // pivot row has no coefficients for free variables.
    for (int c = 0; c < system.n; ++c) {
        if (system.pivotRow[c] == -1 &&
            abs(system.a[p][c]) > 1e-10) {
            return {false, 0, 0};
        }
    }

    return {
        true,
        static_cast<long long>(llround(system.a[p][system.n])),
        static_cast<long long>(llround(system.a[p][system.n + 1]))
    };
}
}

Day07Result solve(istream& file) {
    System system = parseEquations(file);

    int n = system.ids.size();
    int target1 = system.ids["SHOVEL"];
    int target2 = system.ids["X"];

    ReducedSystem reduced = reduceSystem(system.equations, n);

    return {
        answerFor(reduced, target1),
        answerFor(reduced, target2)
    };
}

Day07Result solveFile(const string& inputPath) {
    auto file = utils::openInput(inputPath);
    return solve(file);
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    string path = utils::inputPath(argc, argv);
    ifstream file(path);
    if (!file) {
        cerr << "Cannot open " << path << '\n';
        return 1;
    }

    Day07Result result = solve(file);

    auto printAnswer = [](const string& name, const Day07Location& location) {
        if (!location.determined) {
            cout << name << ": cannot be determined\n";
            return;
        }

        cout << name << ": " << location.x << ","
             << location.y << '\n';
    };

    printAnswer("Part 1 (SHOVEL)", result.part1);
    printAnswer("Part 2 (X)", result.part2);

    return 0;
}
#endif
