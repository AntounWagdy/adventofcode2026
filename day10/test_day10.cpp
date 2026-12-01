#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day10.hpp"

static const long long kExpectedPart1 = 36480204800;
static const long long kExpectedPart2 = 725529600;

TEST(Day10, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day10, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
