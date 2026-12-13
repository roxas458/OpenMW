#include <components/sceneutil/workqueue.hpp>

#include <gtest/gtest.h>

#include <memory>

namespace
{
    using namespace SceneUtil;

    struct InspectQueueOnDestruction : WorkItem
    {
        InspectQueueOnDestruction(WorkQueue& queue, bool& destroyed)
            : mQueue(queue)
            , mDestroyed(destroyed)
        {
        }

        ~InspectQueueOnDestruction() override
        {
            EXPECT_EQ(mQueue.getNumItems(), 0);
            mDestroyed = true;
        }

        WorkQueue& mQueue;
        bool& mDestroyed;
    };

    TEST(SceneUtilWorkQueue, stopShouldDestroyPendingItemsOutsideQueueMutex)
    {
        bool destroyed = false;
        WorkQueue queue(0);
        queue.addWorkItem(std::make_shared<InspectQueueOnDestruction>(queue, destroyed));
        ASSERT_EQ(queue.getNumItems(), 1);
        queue.stop();
        EXPECT_TRUE(destroyed);
        EXPECT_EQ(queue.getNumItems(), 0);
        EXPECT_EQ(queue.getNumActiveThreads(), 0);
    }

    TEST(SceneUtilWorkQueue, shouldRestartAfterStop)
    {
        WorkQueue queue(1);
        queue.stop();
        queue.start(1);
        auto item = std::make_shared<WorkItem>();
        queue.addWorkItem(item);
        item->waitTillDone();
        EXPECT_TRUE(item->isDone());
        queue.stop();
        EXPECT_EQ(queue.getNumActiveThreads(), 0);
    }
}
