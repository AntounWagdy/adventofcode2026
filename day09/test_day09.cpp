#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day09.hpp"

static const long long kExpectedPart1 = 7987654246;
static const long long kExpectedPart2 = 8697144750;

TEST(Day09, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day09, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
