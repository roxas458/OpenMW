#ifndef OPENMW_COMPONENTS_SCENEUTIL_BLENDPROGRESS_H
#define OPENMW_COMPONENTS_SCENEUTIL_BLENDPROGRESS_H

#include <algorithm>
#include <cmath>

namespace SceneUtil
{
    // Invalid durations or clocks finish the transition instead of feeding NaN into easing functions.
    inline float blendProgress(float time, float start, float duration)
    {
        if (!std::isfinite(time) || !std::isfinite(start) || !std::isfinite(duration) || duration <= 0.f)
            return 1.f;
        return std::clamp((time - start) / duration, 0.f, 1.f);
    }
}

#endif
