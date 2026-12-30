#pragma once

#include "Library/Nn/JpegDecodeMcuRgb888.hpp"
#include "Types.hpp"

namespace nn { namespace jpeg { class MpAttributes; } }

// What a picture of an MPO file says about itself, such as how far apart the cameras were.
// 0x78 bytes, as far as is known
class nn::jpeg::MpAttributes
{
public:
    bool mHasVersion; // 0
    bool mHasIndividualImageNum; // 1
    bool mHasPanOrientation; // 2
    bool mHasPanOverlapH; // 3
    bool mHasPanOverlapV; // 4
    bool mHasBaseViewpointNum; // 5
    bool mHasConvergenceAngle; // 6
    bool mHasBaselineLength; // 7
    bool mHasVerticalDivergence; // 8
    bool mHasAxisDistanceX; // 9
    bool mHasAxisDistanceY; // A
    bool mHasAxisDistanceZ; // B
    bool mHasYawAngle; // C
    bool mHasPitchAngle; // D
    bool mHasRollAngle; // E
    u8 unkF[0x1];
    char mVersion[4]; // 10
    s32 mIndividualImageNum; // 14
    s32 mPanOrientation; // 18
    nn::jpeg::Rational mPanOverlapH; // 1C
    nn::jpeg::Rational mPanOverlapV; // 24
    s32 mBaseViewpointNum; // 2C
    nn::jpeg::Rational mConvergenceAngle; // 30
    nn::jpeg::Rational mBaselineLength; // 38
    nn::jpeg::Rational mVerticalDivergence; // 40
    nn::jpeg::Rational mAxisDistanceX; // 48
    nn::jpeg::Rational mAxisDistanceY; // 50
    nn::jpeg::Rational mAxisDistanceZ; // 58
    nn::jpeg::Rational mYawAngle; // 60
    nn::jpeg::Rational mPitchAngle; // 68
    nn::jpeg::Rational mRollAngle; // 70
};
