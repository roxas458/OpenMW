#ifndef COMPONENTS_TERRAIN_BUFFERCACHE_H
#define COMPONENTS_TERRAIN_BUFFERCACHE_H

#include <osg/Array>
#include <osg/PrimitiveSet>
#include <osg/ref_ptr>

#include <map>
#include <mutex>

namespace Terrain
{

    /// @brief Implements creation and caching of vertex buffers for terrain chunks.
    class BufferCache
    {
    public:
        /// @param flags first 4*4 bits are LOD deltas on each edge, respectively (4 bits each)
        ///              Higher bits encode native LOD and are ignored here; numVerts already reflects it.
        /// @note Thread safe.
        osg::ref_ptr<osg::DrawElements> getIndexBuffer(unsigned int numVerts, unsigned int flags);

        /// @note Thread safe.
        osg::ref_ptr<osg::Vec2Array> getUVBuffer(unsigned int numVerts);

        void clearCache();

        void releaseGLObjects(osg::State* state);

    private:
        // Index buffers are shared across terrain batches where possible. There is one index buffer for each
        // combination of vertex count and edge LOD deltas.
        std::map<std::pair<unsigned int, unsigned int>, osg::ref_ptr<osg::DrawElements>> mIndexBufferMap;
        std::mutex mIndexBufferMutex;

        std::map<int, osg::ref_ptr<osg::Vec2Array>> mUvBufferMap;
        std::mutex mUvBufferMutex;
    };

}

#endif
