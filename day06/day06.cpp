#include "day06.hpp"

#include "../utils/grid.hpp"
#include "../utils/io.hpp"

#include <bits/stdc++.h>
using namespace std;

using Graph = unordered_map<string, unordered_set<string>>;
using Distances = unordered_map<string, int>;
using Point = utils::Point;

namespace
{
const unordered_map<string, Point> ANCHORS = {
    {"1", {47, 30}},
    {"2", {29, 59}},
    {"3", {56, 35}}
};

Distances bfs(const Graph& graph, const string& start) {
    Distances dist;
    queue<string> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        string u = q.front();
        q.pop();

        for (const string& v : graph.at(u)) {
            if (!dist.count(v)) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

int manhattan(Point a, Point b) {
    return abs(a.first - b.first) +
           abs(a.second - b.second);
}

Graph parseGraph(const vector<string>& lines) {
    Graph graph;

    for (const string& line : lines) {
        if (line.empty())
            continue;

        size_t pos = line.find('-');

        string node = line.substr(0, pos);
        string neighbors = line.substr(pos + 1);

        stringstream ss(neighbors);
        string neighbor;

        while (getline(ss, neighbor, ',')) {
            graph[node].insert(neighbor);
            graph[neighbor].insert(node);
        }
    }

    return graph;
}

vector<string> findCorners(const Graph& graph) {
    vector<string> corners;

    for (const auto& [node, neighbors] : graph) {
        if (neighbors.size() == 2)
            corners.push_back(node);
    }

    assert(corners.size() == 4);
    return corners;
}

unordered_map<string, Distances> bfsFromAll(
    const Graph& graph,
    const vector<string>& starts
) {
    unordered_map<string, Distances> result;

    for (const string& start : starts)
        result[start] = bfs(graph, start);

    return result;
}

string findCenter(const Graph& graph,
                  const vector<string>& corners,
                  const unordered_map<string, Distances>& cornerDist) {
    string center;
    int minMaxDistance = INT_MAX;

    for (const auto& [node, neighbors] : graph) {
        int maxDistance = 0;

        for (const string& corner : corners) {
            maxDistance = max(
                maxDistance,
                cornerDist.at(corner).at(node)
            );
        }

        if (maxDistance < minMaxDistance) {
            minMaxDistance = maxDistance;
            center = node;
        }
    }

    return center;
}

unordered_map<string, Point> reconstructCornerPositions(
    const vector<string>& corners,
    const unordered_map<string, Distances>& anchorDist,
    int width
) {
    int minX = INT_MIN;
    int maxX = INT_MAX;
    int minY = INT_MIN;
    int maxY = INT_MAX;

    for (const auto& [id, p] : ANCHORS) {
        minX = max(minX, p.first - width);
        maxX = min(maxX, p.first);
        minY = max(minY, p.second - width);
        maxY = min(maxY, p.second);
    }

    vector<Point> positions;

    for (int xmin = minX; xmin <= maxX; ++xmin) {
        for (int ymin = minY; ymin <= maxY; ++ymin) {
            positions = {
                {xmin, ymin},
                {xmin, ymin + width},
                {xmin + width, ymin},
                {xmin + width, ymin + width}
            };

            sort(positions.begin(), positions.end());

            do {
                bool valid = true;

                for (int i = 0; i < 4 && valid; ++i) {
                    for (const auto& [anchor, p] : ANCHORS) {
                        if (manhattan(positions[i], p) !=
                            anchorDist.at(anchor).at(corners[i])) {
                            valid = false;
                            break;
                        }
                    }
                }

                if (valid) {
                    unordered_map<string, Point> cornerPositions;
                    for (int i = 0; i < 4; ++i)
                        cornerPositions[corners[i]] = positions[i];
                    return cornerPositions;
                }
            } while (next_permutation(
                positions.begin(), positions.end()
            ));
        }
    }

    throw runtime_error("Could not reconstruct grid corners");
}

Point findTargetPosition(
    const unordered_map<string, Distances>& anchorDist,
    const unordered_map<string, Point>& cornerPositions,
    const unordered_map<string, Distances>& cornerDist
) {
    const string target = "2026";

    int d1 = anchorDist.at("1").at(target);
    // Preserve the original validation that the other two anchors also
    // have a distance to the target.
    anchorDist.at("2").at(target);
    anchorDist.at("3").at(target);

    Point anchor1 = ANCHORS.at("1");
    set<Point> candidates;

    for (int dx = -d1; dx <= d1; ++dx) {
        int dy = d1 - abs(dx);

        candidates.insert({
            anchor1.first + dx,
            anchor1.second + dy
        });

        candidates.insert({
            anchor1.first + dx,
            anchor1.second - dy
        });
    }

    vector<Point> answers;

    for (Point p : candidates) {
        bool valid = true;

        for (const auto& [anchor, position] : ANCHORS) {
            if (manhattan(p, position) !=
                anchorDist.at(anchor).at(target)) {
                valid = false;
                break;
            }
        }

        if (!valid)
            continue;

        for (const auto& [corner, position] : cornerPositions) {
            if (manhattan(p, position) !=
                cornerDist.at(corner).at(target)) {
                valid = false;
                break;
            }
        }

        if (valid)
            answers.push_back(p);
    }

    assert(answers.size() == 1);
    return answers[0];
}
}

Day06Result solve(const std::vector<std::string>& lines) {
    Graph graph = parseGraph(lines);

    int n = graph.size();
    int side = sqrt(n);
    assert(side * side == n);

    vector<string> corners = findCorners(graph);
    auto cornerDist = bfsFromAll(graph, corners);
    string center = findCenter(graph, corners, cornerDist);

    auto anchorDist = bfsFromAll(graph, {"1", "2", "3"});
    auto cornerPositions = reconstructCornerPositions(
        corners, anchorDist, side - 1
    );
    Point target = findTargetPosition(
        anchorDist, cornerPositions, cornerDist
    );

    return {stoll(center), target.first, target.second};
}

Day06Result solveFile(const std::string& inputPath) {
    return solve(utils::readLines(inputPath));
}

#ifndef UNIT_TEST
int main(int argc, char** argv) {
    string path = utils::inputPath(argc, argv);
    ifstream input(path);

    if (!input) {
        cerr << "Cannot open " << path << '\n';
        return 1;
    }

    try {
        Day06Result result = solve(utils::readLines(input));

        cout << "Part 1: " << result.part1 << '\n';
        cout << "Part 2: " << result.part2X << ","
             << result.part2Y << '\n';
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
#endif
