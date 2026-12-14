#include <components/sceneutil/blendprogress.hpp>

#include <gtest/gtest.h>

#include <limits>

namespace
{
    using SceneUtil::blendProgress;

    TEST(SceneUtilBlendProgress, regularTransition)
    {
        EXPECT_FLOAT_EQ(blendProgress(10.f, 10.f, 2.f), 0.f);
        EXPECT_FLOAT_EQ(blendProgress(11.f, 10.f, 2.f), 0.5f);
        EXPECT_FLOAT_EQ(blendProgress(12.f, 10.f, 2.f), 1.f);
    }

    TEST(SceneUtilBlendProgress, clampBeforeStartAndAfterEnd)
    {
        EXPECT_FLOAT_EQ(blendProgress(9.f, 10.f, 2.f), 0.f);
        EXPECT_FLOAT_EQ(blendProgress(20.f, 10.f, 2.f), 1.f);
    }

    TEST(SceneUtilBlendProgress, nonpositiveDurationCompletes)
    {
        EXPECT_FLOAT_EQ(blendProgress(10.f, 10.f, 0.f), 1.f);
        EXPECT_FLOAT_EQ(blendProgress(10.f, 10.f, -1.f), 1.f);
    }

    TEST(SceneUtilBlendProgress, nonfiniteInputsComplete)
    {
        constexpr float nan = std::numeric_limits<float>::quiet_NaN();
        constexpr float inf = std::numeric_limits<float>::infinity();
        EXPECT_FLOAT_EQ(blendProgress(nan, 10.f, 2.f), 1.f);
        EXPECT_FLOAT_EQ(blendProgress(10.f, inf, 2.f), 1.f);
        EXPECT_FLOAT_EQ(blendProgress(10.f, 10.f, nan), 1.f);
        EXPECT_FLOAT_EQ(blendProgress(10.f, 10.f, inf), 1.f);
    }
}
