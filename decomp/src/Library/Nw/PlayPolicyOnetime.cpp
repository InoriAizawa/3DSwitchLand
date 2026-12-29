#include "Library/Nw/PlayPolicyOnetime.hpp"

#include "Types.hpp"

// Stops at the start or the end.
f32 nw::gfx::playPolicyOnetime(f32 startFrame, f32 endFrame, f32 frame)
{
    f32 clampedFrame = frame;
    if (clampedFrame > endFrame) return endFrame;
    if (clampedFrame < startFrame) clampedFrame = startFrame;
    return clampedFrame;
}
