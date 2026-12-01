#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day11.hpp"

static const i128 kExpectedPart1 = 14666648LL;
static const i128 kExpectedPart2 = 242697312013440LL;

TEST(Day11, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day11, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
