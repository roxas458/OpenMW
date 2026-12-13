#include <components/sceneutil/distancefade.hpp>

#include <gtest/gtest.h>

namespace
{
    using SceneUtil::distanceFade;

    TEST(SceneUtilDistanceFade, unlimitedDistanceShouldNotFade)
    {
        EXPECT_FLOAT_EQ(distanceFade(10000.f, 0.f, 0.f), 1.f);
    }

    TEST(SceneUtilDistanceFade, shouldPreserveLinearFade)
    {
        EXPECT_FLOAT_EQ(distanceFade(0.f, 80.f, 100.f), 1.f);
        EXPECT_FLOAT_EQ(distanceFade(80.f, 80.f, 100.f), 1.f);
        EXPECT_FLOAT_EQ(distanceFade(90.f, 80.f, 100.f), 0.5f);
        EXPECT_FLOAT_EQ(distanceFade(100.f, 80.f, 100.f), 0.f);
        EXPECT_FLOAT_EQ(distanceFade(120.f, 80.f, 100.f), 0.f);
    }

    TEST(SceneUtilDistanceFade, equalEndpointsShouldProduceHardCutoff)
    {
        EXPECT_FLOAT_EQ(distanceFade(99.f, 100.f, 100.f), 1.f);
        EXPECT_FLOAT_EQ(distanceFade(100.f, 100.f, 100.f), 0.f);
        EXPECT_FLOAT_EQ(distanceFade(101.f, 100.f, 100.f), 0.f);
    }

    TEST(SceneUtilDistanceFade, reversedEndpointsShouldAvoidInvalidDivision)
    {
        EXPECT_FLOAT_EQ(distanceFade(99.f, 120.f, 100.f), 1.f);
        EXPECT_FLOAT_EQ(distanceFade(100.f, 120.f, 100.f), 0.f);
    }
}
