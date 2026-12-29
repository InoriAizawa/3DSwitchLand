#include "Library/Nw/FloatCurveRepeat.hpp"

#include "Library/Nw/SoundUtil.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 nw::anim::clampAtStart(f32 frame, f32 startFrame, f32 endFrame)
{
    if (frame < startFrame) frame = startFrame;
    return frame;
}

f32 nw::anim::clampAtEnd(f32 frame, f32 startFrame, f32 endFrame)
{
    if (frame > endFrame) frame = endFrame;
    return frame;
}

// The curve is made of two others, whose values are added up.
f32 nw::anim::ResFloatCurve::evaluateSum(f32 frame)
{
    s32* firstCurve = &mSegmentNum;
    s32 segmentNum = mSegmentNum;
    nw::anim::ResFloatCurve* secondCurve = NULL;
    if (segmentNum != 0) firstCurve = (s32*)((u8*)firstCurve + segmentNum);
    s32 segmentOffsets = mSegmentOffsets[0];
    if (segmentNum == 0) firstCurve = (s32*)secondCurve;
    if (segmentOffsets != 0) secondCurve = (nw::anim::ResFloatCurve*)((u8*)this + segmentOffsets + 0x14);
    f32 firstValue = ((nw::anim::ResFloatCurve*)firstCurve)->evaluate(frame);
    return firstValue + secondCurve->evaluate(frame);
}

f32 nw::anim::repeatMirroredBeforeStart(f32 frame, f32 startFrame, f32 endFrame)
{
    s32 repeatNum = toInt(floorF((frame - startFrame) / (endFrame - startFrame)));
    f32 repeatedFrame = frame - (f32)repeatNum * (endFrame - startFrame);
    return (repeatNum & 1) != 0 ? startFrame + endFrame - repeatedFrame : repeatedFrame;
}

f32 nw::anim::repeatBeforeStart(f32 frame, f32 startFrame, f32 endFrame)
{
    return frame - (f32)toInt(floorF((frame - startFrame) / (endFrame - startFrame))) * (endFrame - startFrame);
}

f32 nw::anim::repeatMirroredAfterEnd(f32 frame, f32 startFrame, f32 endFrame)
{
    s32 repeatNum = toInt(floorF((frame - startFrame) / (endFrame - startFrame)));
    f32 repeatedFrame = frame - (f32)repeatNum * (endFrame - startFrame);
    return (repeatNum & 1) != 0 ? startFrame + endFrame - repeatedFrame : repeatedFrame;
}

f32 nw::anim::repeatAfterEnd(f32 frame, f32 startFrame, f32 endFrame)
{
    return frame - (f32)toInt(floorF((frame - startFrame) / (endFrame - startFrame))) * (endFrame - startFrame);
}
