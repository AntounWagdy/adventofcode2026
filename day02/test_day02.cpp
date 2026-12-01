#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day02.hpp"

static const long long kExpectedPart1 = 3692;
static const long long kExpectedPart2 = 6079;

TEST(Day02, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day02, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
