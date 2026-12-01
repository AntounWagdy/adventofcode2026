#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day03.hpp"

static const long long kExpectedPart1 = 314;
static const long long kExpectedPart2 = 1596;

TEST(Day03, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day03, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
