/**
 * @file test_statistics.cpp
 * @brief Тесты производных показателей.
 */
#include <gtest/gtest.h>
#include "Statistics.h"

using namespace grp;

TEST(Statistics, AverageMinMax) {
    Statistics s;
    s.add(2.0);
    s.add(4.0);
    s.add(6.0);
    EXPECT_NEAR(s.average(), 4.0, 1e-9);
    EXPECT_NEAR(s.minimum(), 2.0, 1e-9);
    EXPECT_NEAR(s.maximum(), 6.0, 1e-9);
    EXPECT_EQ(s.count(), 3U);
}

TEST(Statistics, Integral) {
    Statistics s;
    s.add(100.0);
    s.add(120.0);
    s.add(140.0);
    // dt = 1/60 ч, интеграл = (100 + 120 + 140) / 60 = 6.0 м³
    EXPECT_NEAR(s.integral(1.0 / 60.0), 6.0, 1e-9);
}

TEST(Statistics, EmptySafe) {
    Statistics s;
    EXPECT_EQ(s.count(), 0U);
    EXPECT_NEAR(s.average(), 0.0, 1e-9);
    EXPECT_NEAR(s.minimum(), 0.0, 1e-9);
    EXPECT_NEAR(s.maximum(), 0.0, 1e-9);
    EXPECT_NEAR(s.integral(1.0 / 60.0), 0.0, 1e-9);
}
