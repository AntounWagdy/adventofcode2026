#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day04.hpp"

static const long long kExpectedPart1 = 8066;
static const long long kExpectedPart2 = 1959;

TEST(Day04, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day04, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
