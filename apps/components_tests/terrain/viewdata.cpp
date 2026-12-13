#include <components/terrain/quadtreenode.hpp>
#include <components/terrain/viewdata.hpp>

#include <gtest/gtest.h>

namespace
{
    TEST(TerrainViewData, shorterTraversalShouldInvalidateNeighbourLod)
    {
        osg::ref_ptr<Terrain::QuadTreeNode> first
            = new Terrain::QuadTreeNode(nullptr, Terrain::Root, 1.f, osg::Vec2f(0.f, 0.f));
        osg::ref_ptr<Terrain::QuadTreeNode> second
            = new Terrain::QuadTreeNode(nullptr, Terrain::Root, 1.f, osg::Vec2f(1.f, 0.f));
        Terrain::ViewData view;
        view.add(first.get());
        view.add(second.get());
        view.finishTraversal();
        view.resetChanged();

        view.reset();
        view.add(first.get());
        view.finishTraversal();

        EXPECT_TRUE(view.hasChanged());
        view.buildNodeIndex();
        EXPECT_TRUE(view.contains(first.get()));
        EXPECT_FALSE(view.contains(second.get()));
    }

    TEST(TerrainViewData, unchangedTraversalShouldPreserveRenderingNodes)
    {
        osg::ref_ptr<Terrain::QuadTreeNode> node
            = new Terrain::QuadTreeNode(nullptr, Terrain::Root, 1.f, osg::Vec2f(0.f, 0.f));
        Terrain::ViewData view;
        view.add(node.get());
        view.finishTraversal();
        osg::ref_ptr<osg::Group> renderingNode = new osg::Group;
        view.getEntry(0).mRenderingNode = renderingNode;
        view.resetChanged();

        view.reset();
        view.add(node.get());
        view.finishTraversal();

        EXPECT_FALSE(view.hasChanged());
        EXPECT_EQ(view.getEntry(0).mRenderingNode.get(), renderingNode.get());
    }
}
