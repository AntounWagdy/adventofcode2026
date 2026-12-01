#include "day10.hpp"

#include "../utils/grid.hpp"
#include "../utils/io.hpp"

#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

namespace
{
const int INF = 1e9;

const int dr[] = {-1, 1, 0, 0};
const int dc[] = {0, 0, -1, 1};

struct Region {
    vector<string> grid;
    int H = 0, W = 0;
    vector<int> robots, shelters;
    vector<vector<bool>> open;

    explicit Region(vector<string> lines) {
        H = lines.size();
        W = 0;

        for (const auto& s : lines)
            W = max(W, static_cast<int>(s.size()));

        grid = std::move(lines);

        for (auto& s : grid)
            s.resize(W, '#');

        open.assign(H, vector<bool>(W, false));

        for (int r = 0; r < H; ++r) {
            for (int c = 0; c < W; ++c) {
                char ch = grid[r][c];

                if (ch == '.' || ch == '@' || ch == 'S')
                    open[r][c] = true;

                if (ch == '@')
                    robots.push_back(r * W + c);

                if (ch == 'S')
                    shelters.push_back(r * W + c);
            }
        }

        if (robots.size() != shelters.size())
            throw runtime_error("Robot/shelter count mismatch");
    }

    bool passable(int r, int c) const { return open[r][c]; }

    pair<int, int> point(int p) const { return {p / W, p % W}; }
};
}

// ==================================================
// PART 1: Independent movement
// ==================================================

static int solvePart1(const Region& a) {
    int n = a.robots.size();

    vector<vector<int>> cost(n, vector<int>(n, INF));

    for (int i = 0; i < n; ++i) {
        auto dist = utils::gridBfs(
            a.H, a.W, {a.point(a.robots[i])},
            [&](int r, int c) { return a.passable(r, c); }
        );

        for (int j = 0; j < n; ++j) {
            auto [r, c] = a.point(a.shelters[j]);
            int d = dist[r][c];
            cost[i][j] = (d < 0) ? INF : d;
        }
    }

    // Minimum-cost bipartite matching using bitmask DP.
    int FULL = 1 << n;

    vector<int> dp(FULL, INF);
    dp[0] = 0;

    for (int mask = 0; mask < FULL; ++mask) {
        if (dp[mask] == INF)
            continue;

        int i = __builtin_popcount(static_cast<unsigned>(mask));

        if (i == n)
            continue;

        for (int j = 0; j < n; ++j) {
            if (mask & (1 << j))
                continue;

            int nextMask = mask | (1 << j);

            dp[nextMask] = min(
                dp[nextMask],
                dp[mask] + cost[i][j]
            );
        }
    }

    return dp[FULL - 1];
}

// ==================================================
// PART 2: Broadcast movement
// ==================================================

using State = vector<int>;

static string encode(const State& s) {
    string key;
    key.reserve(s.size() * sizeof(int));

    for (int p : s)
        key.append(reinterpret_cast<const char*>(&p), sizeof(p));

    return key;
}

// Move all robots simultaneously.
static State moveState(
    const Region& a,
    const State& state,
    int direction
) {
    vector<int> order = state;

    // Process robots from front to back.
    sort(order.begin(), order.end(),
        [&](int x, int y) {
            int rx = x / a.W, cx = x % a.W;
            int ry = y / a.W, cy = y % a.W;

            if (direction == 0) return rx < ry; // U
            if (direction == 1) return rx > ry; // D
            if (direction == 2) return cx < cy; // L
            return cx > cy;                     // R
        }
    );

    vector<char> occupied(a.H * a.W, false);
    State next;

    for (int p : order) {
        int r = p / a.W;
        int c = p % a.W;

        int nr = r + dr[direction];
        int nc = c + dc[direction];

        int destination = p;

        if (nr >= 0 && nr < a.H &&
            nc >= 0 && nc < a.W &&
            a.open[nr][nc]) {

            int target = nr * a.W + nc;

            // A robot can enter a position vacated by
            // another robot, but not a position occupied
            // by a robot that remains stationary.
            if (!occupied[target])
                destination = target;
        }

        occupied[destination] = true;
        next.push_back(destination);
    }

    sort(next.begin(), next.end());
    return next;
}

// Minimum distance from every cell to a shelter.
static vector<int> buildDistances(const Region& a) {
    vector<utils::Point> starts;
    starts.reserve(a.shelters.size());
    for (int s : a.shelters)
        starts.push_back(a.point(s));

    auto d = utils::gridBfs(
        a.H, a.W, starts,
        [&](int r, int c) { return a.passable(r, c); }
    );

    vector<int> dist(a.H * a.W, INF);

    for (int r = 0; r < a.H; ++r)
        for (int c = 0; c < a.W; ++c)
            if (d[r][c] >= 0)
                dist[r * a.W + c] = d[r][c];

    return dist;
}

struct Node {
    int f, g;
    State state;
    string key;

    bool operator<(const Node& other) const {
        if (f != other.f)
            return f > other.f;

        return g < other.g;
    }
};

static int solvePart2(const Region& a) {
    State start = a.robots;

    sort(start.begin(), start.end());

    int n = start.size();

    vector<int> dist = buildDistances(a);

    vector<char> isShelter(a.H * a.W, false);

    for (int s : a.shelters)
        isShelter[s] = true;

    // Admissible heuristic.
    auto heuristic = [&](const State& s) {
        int sum = 0;
        int maximum = 0;

        for (int p : s) {
            if (dist[p] == INF)
                return INF;

            sum += dist[p];
            maximum = max(maximum, dist[p]);
        }

        return max(maximum, (sum + n - 1) / n);
    };

    // A* search.
    priority_queue<Node> pq;

    unordered_map<string, int> bestG;

    string startKey = encode(start);

    bestG[startKey] = 0;

    pq.push({heuristic(start), 0, start, startKey});

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();

        int g = current.g;
        State& state = current.state;

        if (bestG[current.key] != g)
            continue;

        // Goal: every robot occupies a shelter.
        bool finished = true;

        for (int p : state) {
            if (!isShelter[p]) {
                finished = false;
                break;
            }
        }

        if (finished)
            return g;

        for (int d = 0; d < 4; ++d) {
            State next = moveState(a, state, d);

            if (next == state)
                continue;

            string key = encode(next);
            int ng = g + 1;

            auto it = bestG.find(key);

            if (it != bestG.end() && it->second <= ng)
                continue;

            int h = heuristic(next);

            if (h == INF)
                continue;

            bestG[key] = ng;

            pq.push({ng + h, ng, move(next), move(key)});
        }
    }

    return -1;
}

// ==================================================
// MAIN
// ==================================================

vector<vector<string>> parseRegions(istream& file) {
    return utils::readSections(file);
}

Day10Result solve(const vector<vector<string>>& regions) {
    Day10Result result;

    for (const auto& lines : regions) {
        Region region(lines);

        int p1 = solvePart1(region);
        int p2 = solvePart2(region);

        result.regions.push_back({p1, p2});
        result.part1 *= p1;
        result.part2 *= p2;
    }

    return result;
}

Day10Result solveFile(const string& inputPath) {
    auto file = utils::openInput(inputPath);
    return solve(parseRegions(file));
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string path = utils::inputPath(argc, argv);

    try {
        Day10Result result = solveFile(path);

        for (int i = 0; i < static_cast<int>(result.regions.size()); ++i) {
            int p1 = result.regions[i].first;
            int p2 = result.regions[i].second;

            cout << "Region " << i + 1 << "\n";
            cout << "Part 1: " << p1 << "\n";
            cout << "Part 2: " << p2 << "\n\n";
        }

        cout << "Final Part 1: " << result.part1 << "\n";
        cout << "Final Part 2: " << result.part2 << "\n";
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
#endif
