#include "Library/Nw/PlayPolicyLoop.hpp"

#include "Library/Math/FmodF.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Types.hpp"

// A frame past the end goes on from the start, one before the start from the end.
f32 nw::gfx::playPolicyLoop(f32 startFrame, f32 endFrame, f32 frame)
{
    if (endFrame - startFrame == 0.0f) return startFrame;
    f32 offset = frame - startFrame;
    if (offset < 0.0f) offset = offset + (floorF(-offset / (endFrame - startFrame)) + 1.0f) * (endFrame - startFrame);
    return fmodF(offset, endFrame - startFrame) + startFrame;
}
