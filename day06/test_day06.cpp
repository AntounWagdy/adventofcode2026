#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day06.hpp"

static const long long kExpectedPart1 = 1500;
static const int kExpectedPart2X = 27;
static const int kExpectedPart2Y = 44;

TEST(Day06, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day06, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2X, kExpectedPart2X);
    EXPECT_EQ(result.part2Y, kExpectedPart2Y);
}
