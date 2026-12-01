#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day07.hpp"

static const long long kExpectedPart1X = 19154;
static const long long kExpectedPart1Y = 14022;
static const long long kExpectedPart2X = 11472;
static const long long kExpectedPart2Y = 12765;

TEST(Day07, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_TRUE(result.part1.determined);
    EXPECT_EQ(result.part1.x, kExpectedPart1X);
    EXPECT_EQ(result.part1.y, kExpectedPart1Y);
}

TEST(Day07, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_TRUE(result.part2.determined);
    EXPECT_EQ(result.part2.x, kExpectedPart2X);
    EXPECT_EQ(result.part2.y, kExpectedPart2Y);
}
