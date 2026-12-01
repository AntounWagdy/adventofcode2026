#include "day12.hpp"

#include "../utils/grid.hpp"
#include "../utils/io.hpp"
#include "../utils/string.hpp"

#include <algorithm>
#include <array>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

using ll = long long;
using ull = unsigned long long;

namespace
{
constexpr int N = 19;
constexpr int LEVELS = 9;          // start map + 8 expansions
constexpr char TOP = 'T';
enum { T = 0, B = 1, L = 2, R = 3 };   // sides
constexpr ll INF = LLONG_MAX / 4;

struct Entry {
    int sa;
    ll ia;
    int sb;
    ll ib;
    ll d;
};   // port a -> port b, distance d

using Table = vector<Entry>;
using Doorways = array<pair<int, int>, 4>;

// ---------- parsing ----------

RoomMap parseRooms(const string& path) {
    vector<string> lines;

    try {
        lines = utils::readLines(path);
    } catch (const exception&) {
        cerr << "cannot open " << path << "\n";
        exit(1);
    }

    for (auto& line : lines)
        line = utils::trimRight(line, " \r\n");

    RoomMap rooms;

    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].size() >= 8 && lines[i].rfind("Room \"", 0) == 0) {
            char name = lines[i][6];
            Room rm;
            size_t p = i + 2;                       // skip blank line
            for (int k = 0; k < N; ++k)
                rm.map.push_back(lines[p++]);
            ++p;                                    // blank line
            for (int k = 0; k < N; ++k)
                rm.maze.push_back(lines[p++]);
            rooms[name] = rm;
        }
    }

    return rooms;
}

// ---------- level 0: BFS inside one room ----------

Doorways doorwayPositions() {
    int mid = N / 2;
    Doorways P{};
    P[T] = {0, mid};
    P[B] = {N - 1, mid};
    P[L] = {mid, 0};
    P[R] = {mid, N - 1};
    return P;
}

Table roomTable(const Room& rm) {
    const Doorways P = doorwayPositions();
    Table tb;

    for (int x = 0; x < 4; ++x) {
        const auto [sx, sy] = P[x];
        if (rm.maze[sx][sy] != '.')
            continue;

        auto d = utils::gridBfs(
            N, N, {P[x]},
            [&](int r, int c) { return rm.maze[r][c] == '.'; }
        );

        for (int y = 0; y < 4; ++y) {
            const auto [yr, yc] = P[y];
            if (y != x && d[yr][yc] >= 0)
                tb.push_back({x, 0, y, 0, d[yr][yc]});
        }
    }

    return tb;
}

// node key = (row, col, side, idx) packed into 64 bits
inline ull key(int r, int c, int s, ll i) {
    return ((ull)i << 12) | ((ull)r << 7) | ((ull)c << 2) | (ull)s;
}

struct LevelGraph {
    unordered_map<ull, int> id;
    vector<vector<pair<int, ll>>> adj;
    vector<array<ll, 4>> meta;                    // r, c, side, idx per node
};

LevelGraph buildLevelGraph(
    const Room& rmX,
    const map<char, Table>& prev
) {
    LevelGraph graph;

    auto getId = [&](int r, int c, int s, ll i) {
        ull k = key(r, c, s, i);
        auto it = graph.id.find(k);
        if (it != graph.id.end())
            return it->second;

        int v = static_cast<int>(graph.meta.size());
        graph.id[k] = v;
        graph.adj.emplace_back();
        graph.meta.push_back({r, c, s, i});
        return v;
    };

    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            char t = rmX.map[r][c];
            auto tableIt = prev.find(t);
            if (tableIt == prev.end())
                continue;

            for (const auto& e : tableIt->second) {   // edges inside the sub-block
                int a = getId(r, c, e.sa, e.ia);
                int b = getId(r, c, e.sb, e.ib);
                graph.adj[a].push_back({b, e.d});
            }
        }
    }

    int cnt = static_cast<int>(graph.meta.size());

    for (int v = 0; v < cnt; ++v) {              // edges between neighbours (cost 1)
        int r = graph.meta[v][0];
        int c = graph.meta[v][1];
        int s = graph.meta[v][2];
        ll i = graph.meta[v][3];

        if (s == R && c + 1 < N) {
            auto it = graph.id.find(key(r, c + 1, L, i));
            if (it != graph.id.end()) {
                graph.adj[v].push_back({it->second, 1});
                graph.adj[it->second].push_back({v, 1});
            }
        }

        if (s == B && r + 1 < N) {
            auto it = graph.id.find(key(r + 1, c, T, i));
            if (it != graph.id.end()) {
                graph.adj[v].push_back({it->second, 1});
                graph.adj[it->second].push_back({v, 1});
            }
        }
    }

    return graph;
}

bool onOuterEdge(const array<ll, 4>& node) {
    ll r = node[0], c = node[1];
    int s = static_cast<int>(node[2]);
    return (s == T && r == 0) || (s == B && r == N - 1) ||
           (s == L && c == 0) || (s == R && c == N - 1);
}

ll portIndex(const array<ll, 4>& node, ll portsPerSide) {
    ll r = node[0], c = node[1];
    int s = static_cast<int>(node[2]);
    ll i = node[3];
    return ((s == T || s == B) ? c : r) * portsPerSide + i;
}

// Build the compressed port table for one block at a given level.
Table buildLevelTable(
    const Room& rmX,
    const map<char, Table>& prev,
    ll portsPerSide
) {
    LevelGraph graph = buildLevelGraph(rmX, prev);
    int cnt = static_cast<int>(graph.meta.size());

    Table tb;
    vector<ll> dist(cnt);

    // Dijkstra from every outer doorway
    for (int src = 0; src < cnt; ++src) {
        if (!onOuterEdge(graph.meta[src]))
            continue;

        fill(dist.begin(), dist.end(), INF);
        priority_queue<
            pair<ll, int>,
            vector<pair<ll, int>>,
            greater<>
        > pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u])
                continue;

            for (auto [v, w] : graph.adj[u]) {
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        for (int t = 0; t < cnt; ++t) {
            if (t != src && dist[t] < INF && onOuterEdge(graph.meta[t])) {
                tb.push_back({
                    static_cast<int>(graph.meta[src][2]),
                    portIndex(graph.meta[src], portsPerSide),
                    static_cast<int>(graph.meta[t][2]),
                    portIndex(graph.meta[t], portsPerSide),
                    dist[t]
                });
            }
        }
    }

    return tb;
}

long long shortestLeftToRight(const Table& table) {
    ll best = INF;

    for (const auto& e : table)
        if (e.sa == L && e.sb == R)
            best = min(best, e.d);

    return best;
}
}

RoomMap loadInput(const string& path) {
    return parseRooms(path);
}

long long solveRooms(const RoomMap& rooms, int levels) {
    map<char, Table> prev;

    for (const auto& [name, rm] : rooms)
        prev[name] = roomTable(rm);

    ll portsPerSide = 1;                         // ports per side of a sub-block

    for (int lvl = 1; lvl <= levels; ++lvl) {
        map<char, Table> out;

        for (const auto& [name, rmX] : rooms) {
            if (lvl == levels && name != TOP)
                continue;

            out[name] = buildLevelTable(rmX, prev, portsPerSide);
        }

        prev = move(out);
        portsPerSide *= N;

        // debug print: stored port pairs
        if (lvl <= 2) {
            cerr << "level " << lvl << " {";
            for (const auto& [k, v] : prev)
                cerr << "'" << k << "': " << v.size() << ", ";
            cerr << "}\n";
        } else {
            size_t tot = 0;
            for (const auto& [k, v] : prev)
                tot += v.size();
            cerr << "level " << lvl << " " << tot << "\n";
        }
    }

    auto topIt = prev.find(TOP);
    if (topIt == prev.end())
        return INF;
    return shortestLeftToRight(topIt->second);
}

long long solveFile(const string& path, int levels) {
    return solveRooms(loadInput(path), levels);
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    string path = utils::inputPath(argc, argv);
    auto rooms = loadInput(path);

    cerr << "parsed " << rooms.size() << " rooms\n";

    for (const auto& [name, rm] : rooms)       // sanity check
        for (const auto& row : rm.map)
            for (char ch : row)
                if (!rooms.count(ch)) {
                    cerr << "missing room " << ch << "\n";
                    return 1;
                }

    cout << solveRooms(rooms, LEVELS) << "\n";
}
#endif
