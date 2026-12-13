#ifndef OPENMW_COMPONENTS_SCENEUTIL_DISTANCEFADE_H
#define OPENMW_COMPONENTS_SCENEUTIL_DISTANCEFADE_H

#include <algorithm>

namespace SceneUtil
{
    // A nonpositive end means unlimited distance; equal endpoints mean a hard cutoff.
    inline float distanceFade(float distance, float start, float end)
    {
        if (end <= 0.f)
            return 1.f;
        if (distance >= end)
            return 0.f;
        if (distance <= start || end <= start)
            return 1.f;
        return 1.f - std::clamp((distance - start) / (end - start), 0.f, 1.f);
    }
}

#endif
