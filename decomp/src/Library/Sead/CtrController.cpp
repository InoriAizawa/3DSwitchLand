#include "Library/Sead/CtrController.hpp"

#include "Library/Nn/PadStickClampMode.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "Library/Sead/CtrControllerTypes.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// The scale makes the stick's edge reachable only slowly, so that small moves near it count.
void nn::hid::PadReader::NormalizeStickWithScale(f32* outX, f32* outY, s32 x, s32 y)
{
    f32 range;
    f32 rangeStep;
    f32 directionX;
    f32 directionY;
    f32 stickRangeChange2;
    f32 lengthChange = 0.0f;
    PadStickClampMode stickClampMode = mStickClampMode;
    if (stickClampMode == cPadStickClampMode_Circle) {
        range = (f32)(mThreshold - mMinOfStickClampCircle);
    } else if (stickClampMode == cPadStickClampMode_Cross) {
        range = (f32)(mThreshold - mMinOfStickClampCross);
    } else if (stickClampMode == cPadStickClampMode_Minimum) {
        range = (f32)(mThreshold - mMinOfStickClampMinimum);
    }
    f32 length = __builtin_sqrtf((f32)(y * y + (s16)x * (s16)x));
    if (length == 0.0f) {
        directionX = 0.0f;
        directionY = 0.0f;
    } else {
        f32 previousStickLength = mPreviousStickLength;
        directionX = (f32)x / length;
        directionY = (f32)y / length;
        lengthChange = length - previousStickLength;
        if (!(length >= range)) {
            if (previousStickLength >= range) {
                mStickRangeChange = lengthChange;
            } else {
                f32 stickRangeChange = mStickRangeChange;
                if (!(stickRangeChange < lengthChange)) stickRangeChange = lengthChange;
                mStickRangeChange = stickRangeChange;
            }
            directionX *= length / range;
            directionY *= length / range;
        } else {
            if (!(previousStickLength < range)) {
                stickRangeChange2 = mStickRangeChange;
                if (stickRangeChange2 < lengthChange) stickRangeChange2 = lengthChange;
            } else {
                stickRangeChange2 = mPreviousStickLengthChange;
                if (stickRangeChange2 < lengthChange) {
                    mStickRangeChange = lengthChange;
                    goto L4D;
                }
            }
            mStickRangeChange = stickRangeChange2;
        }
    }
L4D:;
    f32 scale = mScale;
    f32 rangeMax = scale > 1.0f ? scale * range : range;
    f32 stickRangeChange3 = mStickRangeChange;
    f32 x8 = stickRangeChange3;
    if (!(length >= range)) {
        if (x8 > -1.0f) stickRangeChange3 = -1.0f;
    } else if (x8 <= 1.0f) {
        stickRangeChange3 = 1.0f;
    }
    mStickRangeChange = stickRangeChange3;
    if (stickClampMode == cPadStickClampMode_Circle) {
        rangeStep = (f32)(mMaxOfStickClampCircle - mMinOfStickClampCircle) * 0.0068965517f;
    } else if (stickClampMode == cPadStickClampMode_Cross) {
        rangeStep = (f32)(mMaxOfStickClampCross - mMinOfStickClampCross) * 0.0068965517f;
    } else if (stickClampMode == cPadStickClampMode_Minimum) {
        rangeStep = (f32)(mMaxOfStickClampMinimum - 0x28) * 0.0068965517f;
    }
    f32 newRange = mStickRange + mStickRangeChange * rangeStep;
    mStickRange = newRange;
    if (newRange < range) {
        mStickRange = range;
    } else {
        if (newRange > rangeMax) newRange = rangeMax;
        mStickRange = newRange;
        range = mStickRange;
    }
    f32 ratio = range / rangeMax;
    f32 normalizedX = ratio * directionX;
    f32 normalizedY = ratio * directionY;
    f32 squaredLength = normalizedX * normalizedX + normalizedY * normalizedY;
    if (squaredLength > 1.0f) {
        normalizedX = normalizedX / __builtin_sqrtf(squaredLength);
        normalizedY = normalizedY / __builtin_sqrtf(squaredLength);
    }
    mPreviousStickLength = length;
    mPreviousStickLengthChange = lengthChange;
    *outX = normalizedX;
    *outY = normalizedY;
}

// Puts the console's buttons where sead's pads have them. Bits 28 to 31 are the Circle Pad's four directions.
void sead::CtrController::calcImpl()
{
    sead::Vector2f position;
    sead::CtrDevice* readFlags = sead::castToCtrDevice(mMgr->getControlDevice(2));
    sead::CtrDevice* ctrDevice = readFlags;
    if (ctrDevice) {
        if ((s32)(ctrDevice->mReadFlags & 1) != 0) {
            u32 hold = ctrDevice->mPadStatus.mHold;
            mBase.mPadHold = 0;
            if ((s32)(hold & 1) != 0) mBase.mPadHold = 1;
            u32 padHold = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 2) >> 1) != 0 ? (s32)(padHold | 2) : (s32)(padHold & ~2);
            u32 padHold2 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 8) >> 3) != 0 ? (s32)(padHold2 | 0x800) : (s32)(padHold2 & ~0x800);
            u32 padHold3 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 16) >> 4) != 0 ? (s32)(padHold3 | 0x80000) : (s32)(padHold3 & ~0x80000);
            u32 padHold4 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 32) >> 5) != 0 ? (s32)(padHold4 | 0x40000) : (s32)(padHold4 & ~0x40000);
            u32 padHold5 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 64) >> 6) != 0 ? (s32)(padHold5 | 0x10000) : (s32)(padHold5 & ~0x10000);
            u32 padHold6 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 128) >> 7) != 0 ? (s32)(padHold6 | 0x20000) : (s32)(padHold6 & ~0x20000);
            u32 padHold7 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x100) >> 8) != 0 ? (s32)(padHold7 | 0x4000) : (s32)(padHold7 & ~0x4000);
            u32 padHold8 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x200) >> 9) != 0 ? (s32)(padHold8 | 0x2000) : (s32)(padHold8 & ~0x2000);
            u32 padHold9 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x400) >> 0xA) != 0 ? (s32)(padHold9 | 8) : (s32)(padHold9 & ~8);
            u32 padHold10 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x800) >> 0xB) != 0 ? (s32)(padHold10 | 16) : (s32)(padHold10 & ~16);
            u32 padHold11 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x1000) >> 0xC) != 0 ? (s32)(padHold11 | 128) : (s32)(padHold11 & ~128);
            u32 padHold12 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 4) >> 2) != 0 ? (s32)(padHold12 | 0x1000) : (s32)(padHold12 & ~0x1000);
            u32 padHold13 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x10000000) >> 0x1C) != 0 ? (s32)(padHold13 | 0x800000) : (s32)(padHold13 & ~0x800000);
            u32 padHold14 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x20000000) >> 0x1D) != 0 ? (s32)(padHold14 | 0x400000) : (s32)(padHold14 & ~0x400000);
            u32 padHold15 = mBase.mPadHold;
            s32 newHold = (s32)((hold & 0x40000000) >> 0x1E) != 0 ? (s32)(padHold15 | 0x100000) : (s32)(padHold15 & ~0x100000);
            mBase.mPadHold = newHold;
            mBase.mPadHold = (s32)(hold >> 0x1F) != 0 ? newHold | 0x200000 : newHold & ~0x200000;
            ctrDevice->mPadReader->NormalizeStickWithScale(&mBase.mLeftStick.x, &mBase.mLeftStick.y, ctrDevice->mPadStatus.mStickX, ctrDevice->mPadStatus.mStickY);
            mBase.mRightStick.x = 0.0f;
            mBase.mRightStick.y = 0.0f;
            mBase.mLeftAnalogTrigger = 0.0f;
            mBase.mRightAnalogTrigger = 0.0f;
        }
        readFlags = (sead::CtrDevice*)ctrDevice->mReadFlags;
        if (((s32)readFlags & 2) != 0) {
            f32 x9 = (f32)(u32)ctrDevice->mTouchPanelStatus.mY;
            position.x = (f32)(u32)ctrDevice->mTouchPanelStatus.mX;
            position.y = x9;
            readFlags = (sead::CtrDevice*)&mBase;
            ((sead::ControllerBase*)readFlags)->setPointerWithBound(ctrDevice->mTouchPanelStatus.mIsTouched == 1 ? 1 : 0, true, position);
        }
    }
}

sead::CtrController::CtrController(sead::ControllerMgr* mgr)
    : sead::Controller(mgr)
{
    mId = 2;
    mBase.mLeftStickCrossStartBit = -1;
    mBase.mRightStickCrossStartBit = -1;
}

sead::CtrDevice* sead::castToCtrDevice(sead::ControlDevice* device)
{
    sead::CtrDevice* casted = sead::DynamicCast<sead::CtrDevice>(device);
    return casted ? casted : casted;
}
