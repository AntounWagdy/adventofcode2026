#pragma once

#include <array>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace utils
{
using Point = std::pair<int, int>;

struct PointHash
{
    size_t operator()(const Point& p) const
    {
        return std::hash<int>{}(p.first) ^
               (std::hash<int>{}(p.second) << 1);
    }
};

constexpr std::array<int, 4> kDr{-1, 1, 0, 0};
constexpr std::array<int, 4> kDc{0, 0, -1, 1};

inline bool inBounds(int r, int c, int height, int width)
{
    return r >= 0 && r < height && c >= 0 && c < width;
}

template <typename Passable>
std::vector<std::vector<int>> gridBfs(
    int height,
    int width,
    const std::vector<Point>& starts,
    Passable passable
)
{
    std::vector<std::vector<int>> distances(
        height, std::vector<int>(width, -1)
    );
    std::queue<Point> queue;

    for (const auto& [r, c] : starts)
    {
        if (!inBounds(r, c, height, width))
            continue;
        if (distances[r][c] != -1 || !passable(r, c))
            continue;
        distances[r][c] = 0;
        queue.push({r, c});
    }

    while (!queue.empty())
    {
        auto [r, c] = queue.front();
        queue.pop();

        for (int d = 0; d < 4; ++d)
        {
            int nr = r + kDr[d];
            int nc = c + kDc[d];

            if (!inBounds(nr, nc, height, width))
                continue;
            if (distances[nr][nc] != -1 || !passable(nr, nc))
                continue;

            distances[nr][nc] = distances[r][c] + 1;
            queue.push({nr, nc});
        }
    }

    return distances;
}
}
