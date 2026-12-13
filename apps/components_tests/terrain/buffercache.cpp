#include <components/terrain/buffercache.hpp>

#include <gtest/gtest.h>

namespace
{
    TEST(TerrainBufferCache, shouldReuseIndexBuffersAcrossNativeLodLevels)
    {
        Terrain::BufferCache cache;
        const auto first = cache.getIndexBuffer(9, 0);
        const auto second = cache.getIndexBuffer(9, 1u << 16);
        EXPECT_EQ(first.get(), second.get());
    }

    TEST(TerrainBufferCache, shouldKeepDifferentEdgeStitchingBuffers)
    {
        Terrain::BufferCache cache;
        const auto plain = cache.getIndexBuffer(9, 0);
        const auto stitched = cache.getIndexBuffer(9, 1);
        EXPECT_NE(plain.get(), stitched.get());
        EXPECT_EQ(stitched.get(), cache.getIndexBuffer(9, 1 | (2u << 16)).get());
    }

    TEST(TerrainBufferCache, shouldKeepDifferentVertexCounts)
    {
        Terrain::BufferCache cache;
        EXPECT_NE(cache.getIndexBuffer(9, 0).get(), cache.getIndexBuffer(17, 0).get());
    }
}
