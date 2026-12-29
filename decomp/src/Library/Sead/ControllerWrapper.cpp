#include "Library/Sead/ControllerWrapper.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Sead/AtanSample.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

extern u8 cDefaultPadBits[28];
extern sead::AtanSample cAtanTable[129];

// The angle, a full circle being 2^32, for a ratio from 0 to 1.
s32 atanTable(f32 ratio)
{
    f32 position = ratio * 128.0f;
    sead::AtanSample* sample = &cAtanTable[toInt(position)];
    return toUInt(sample->mDelta * (position - (f32)toInt(position))) + sample->mAngle;
}

void sead::ControllerWrapper::setIdle_()
{
    mBase.mPadHold = 0;
    mBase.mPadTrig = 0;
    mBase.mPadRelease = 0;
    mBase.mPadRepeat = 0;
    mBase.mPointerFlag = 0;
    s32 padBitNum = mBase.mPadBitNum;
    if (padBitNum > 0) {
        s32 clearedNum = padBitNum & 1;
        s32 index = 0;
        if (clearedNum == 1) {
            index = 1;
            mBase.mPadHoldFrames[0] = 0;
        }
        if (padBitNum > clearedNum) {
            do {
                mBase.mPadHoldFrames[index] = 0;
                clearedNum += 2;
                mBase.mPadHoldFrames[index + 1] = 0;
                index += 2;
            } while (mBase.mPadBitNum > clearedNum);
        }
    }
    mBase.mPointer.x = cInvalidPointer.x;
    mBase.mPointer.y = cInvalidPointer.y;
    mBase.mPointerInt[0] = cInvalidPointerInt[0];
    mBase.mPointerInt[1] = cInvalidPointerInt[1];
    mBase.mLeftStick.x = 0.0f;
    mBase.mLeftStick.y = 0.0f;
    mBase.mRightStick.x = 0.0f;
    mBase.mRightStick.y = 0.0f;
    mBase.mLeftAnalogTrigger = 0.0f;
    mBase.mRightAnalogTrigger = 0.0f;
}

u32 sead::ControllerBase::createStickCrossMask(u32 prevHold, const sead::Vector2f& stick, s32 startBit, f32 thresholdHold, f32 thresholdRelease)
{
    s32 mask;
    s32 angle;
    f32 x = stick.x;
    f32 y = stick.y;
    f32 length = __builtin_sqrtf(x * x + y * y);
    if (!(length < thresholdRelease)) {
        s32 downMask = lsl(1, startBit + 1);
        s32 leftMask = lsl(1, startBit + 2);
        s32 rightMask = lsl(1, startBit + 3);
        if (!(thresholdHold > length) || (s32)((lsl(1, startBit) | downMask | leftMask | rightMask) & prevHold) != 0) {
            if (x != 0.0f || y != 0.0f) {
                if (!(x >= 0.0f)) {
                    if (!(y >= 0.0f)) {
                        if (!(x <= y)) {
                            angle = (s32)(s32)0xC0000000 - atanTable(x / y);
                        } else {
                            angle = atanTable(y / x) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-x >= y)) {
                        angle = atanTable(-x / y) + 0x40000000;
                    } else {
                        angle = (s32)(s32)0x80000000 - atanTable(y / -x);
                    }
                } else if (!(y >= 0.0f)) {
                    if (!(x >= -y)) {
                        angle = atanTable(x / -y) + (s32)(s32)0xC0000000;
                    } else {
                        angle = -atanTable(-y / x);
                    }
                } else if (!(x >= y)) {
                    angle = 0x40000000 - atanTable(x / y);
                } else {
                    angle = atanTable(y / x);
                }
                if ((u32)angle >= 0x10000000) {
                    if ((u32)angle < 0x30000000) {
                        mask = rightMask | lsl(1, startBit);
                        return mask;
                    }
                    if ((u32)angle < 0x50000000) {
                        mask = lsl(1, startBit);
                        return mask;
                    }
                    if ((u32)angle < 0x70000000) {
                        mask = leftMask | lsl(1, startBit);
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0x90000000) {
                        mask = leftMask;
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0xB0000000) {
                        mask = leftMask | downMask;
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0xD0000000) {
                        mask = downMask;
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0xF0000000) {
                        mask = rightMask | downMask;
                        return mask;
                    }
                }
            }
            return rightMask;
        }
    }
    mask = 0;
    return mask;
}

void sead::ControllerBase::setPointerWithBound(bool isOn, bool isTouchKeyHold, const sead::Vector2f& position)
{
    s32 newPointerFlag;
    u32 pointerFlag;
    if (isOn) {
        f32 minX = mPointerBound.mMin.x;
        f32 maxX = mPointerBound.mMax.x;
        if (!(minX > maxX)) {
            f32 minY = mPointerBound.mMin.y;
            f32 maxY = mPointerBound.mMax.y;
            if (!(minY > maxY)) {
                f32 positionX = position.x;
                if (minX <= positionX && positionX <= maxX) {
                    f32 positionY = position.y;
                    if (minY <= positionY && positionY <= maxY) {
                        mPointer.x = positionX - minX;
                        mPointer.y = position.y - minY;
                        goto L24;
                    }
                }
                isOn = false;
                goto L24;
            }
        }
        mPointer.x = position.x;
        mPointer.y = position.y;
    L24:;
        if (isOn) {
            newPointerFlag = mPointerFlag | 1;
            goto L2A;
        }
    }
    newPointerFlag = mPointerFlag & ~1;
L2A:;
    mPointerFlag = newPointerFlag;
    s32 touchKeyBit = mTouchKeyBit;
    if (touchKeyBit < 0) {
        pointerFlag = mPointerFlag;
        if ((s32)(pointerFlag & 8) == 0) return;
    } else {
        u32 padHold = mPadHold;
        mPadHold = (isOn & isTouchKeyHold) != 0 ? (s32)(lsl(1, touchKeyBit) | padHold) : (s32)(padHold & ~lsl(1, touchKeyBit));
        pointerFlag = mPointerFlag;
        if ((s32)(pointerFlag & 8) == 0) return;
    }
    if ((s32)(pointerFlag & 1) == 0) {
        mPointer.x = cInvalidPointer.x;
        mPointer.y = cInvalidPointer.y;
    }
    mPointerFlag &= ~8;
}

void sead::ControllerBase::updateDerivativeParams(u32 prevHold, bool wasPointerOn)
{
    s32 newPointerFlag;
    s32 leftStickCrossStartBit = mLeftStickCrossStartBit;
    u32 stickMask = 0;
    if (leftStickCrossStartBit >= 0) stickMask = createStickCrossMask(prevHold, mLeftStick, leftStickCrossStartBit, mLeftStickCrossThresholdHold, mLeftStickCrossThresholdRelease);
    s32 rightStickCrossStartBit = mRightStickCrossStartBit;
    if (rightStickCrossStartBit >= 0) stickMask |= createStickCrossMask(prevHold, mRightStick, rightStickCrossStartBit, mRightStickCrossThresholdHold, mRightStickCrossThresholdRelease);
    s32 leftStickCrossStartBit2 = mLeftStickCrossStartBit;
    u32 padHold = mPadHold;
    s32 crossBits = leftStickCrossStartBit2 < 0 ? 0 : lsl(1, leftStickCrossStartBit2) | lsl(1, leftStickCrossStartBit2 + 1) | lsl(1, leftStickCrossStartBit2 + 2) | lsl(1, leftStickCrossStartBit2 + 3);
    s32 rightStickCrossStartBit2 = mRightStickCrossStartBit;
    if (rightStickCrossStartBit2 >= 0) crossBits = crossBits | lsl(1, rightStickCrossStartBit2) | lsl(1, rightStickCrossStartBit2 + 1) | lsl(1, rightStickCrossStartBit2 + 2) | lsl(1, rightStickCrossStartBit2 + 3);
    s32 hold = padHold & ~crossBits | stickMask;
    mPadHold = hold;
    mPadTrig = hold & ~prevHold;
    mPadRelease = prevHold & ~hold;
    mPadRepeat = 0;
    for (s32 i = 0; mPadBitNum > i; i++) {
        s32 bit = lsl(1, i);
        if ((s32)(mPadHold & bit) == 0) {
            mPadHoldFrames[i] = 0;
        } else {
            s32 repeatEntry = (s32)((u8*)this + i);
            u8 interval = field<u8>(repeatEntry, 0xC8);
            if (interval != 0) {
                u8 delay = field<u8>(repeatEntry, 0xA8);
                s32 holdFrame = mPadHoldFrames[i];
                if (delay == holdFrame || (delay < (u32)holdFrame && (s32)((u32)(holdFrame - delay) % interval) == 0)) mPadRepeat |= bit;
            }
            s32 holdFrameEntry = (s32)((u8*)this + i * 4);
            field<s32>(holdFrameEntry, 0x28)++;
        }
    }
    if (!wasPointerOn) {
        u32 pointerFlag = mPointerFlag;
        if ((s32)(pointerFlag & 1) != 0) {
            newPointerFlag = pointerFlag | 2;
            goto L63;
        }
    }
    newPointerFlag = mPointerFlag & ~2;
L63:;
    mPointerFlag = newPointerFlag;
    mPointerFlag = wasPointerOn && (newPointerFlag & 1) == 0 ? newPointerFlag | 4 : newPointerFlag & ~4;
    mPointerInt[0] = toInt(mPointer.x);
    mPointerInt[1] = toInt(mPointer.y);
}

sead::ControllerBase::ControllerBase(s32 padBitNum, s32 leftStickCrossStartBit, s32 rightStickCrossStartBit, s32 touchKeyBit)
{
    mPadTrig = 0;
    mPadRelease = 0;
    mPadRepeat = 0;
    mPointerFlag = 0;
    f32 cInvalidPointerInt2 = flt(cInvalidPointerInt[1]);
    (f32&)mPointerInt[0] = flt(cInvalidPointerInt[0]);
    (f32&)mPointerInt[1] = cInvalidPointerInt2;
    mPointerBound.mMin.x = 3.40282347e38f;
    mPointerBound.mMin.y = 3.40282347e38f;
    mPointerBound.mMax.x = -3.40282347e38f;
    mPointerBound.mMax.y = -3.40282347e38f;
    mLeftStickCrossThresholdHold = 0.5f;
    mRightStickCrossThresholdHold = 0.5f;
    mLeftStickCrossThresholdRelease = 0.25f;
    mRightStickCrossThresholdRelease = 0.25f;
    mPadBitNum = padBitNum;
    mLeftStickCrossStartBit = leftStickCrossStartBit;
    mRightStickCrossStartBit = rightStickCrossStartBit;
    mTouchKeyBit = touchKeyBit;
    mIdleFrame = 0;
    mPadHold = 0;
    mPointer = *&cInvalidPointer;
    mLeftStick.x = 0.0f;
    mLeftStick.y = 0.0f;
    mRightStick.x = 0.0f;
    mRightStick.y = 0.0f;
    mLeftAnalogTrigger = 0.0f;
    mRightAnalogTrigger = 0.0f;
    if (padBitNum > 32) mPadBitNum = 32;
    __aeabi_memset((void*)mRepeatDelays, 32, 0x1E);
    __aeabi_memset((void*)mRepeatIntervals, 32, 1);
    __aeabi_memclr((void*)mPadHoldFrames, 128);
}

void sead::ControllerWrapper::calc(u32 prevHold, bool prevPointerOn)
{
    s32 isTouchKeyHold;
    sead::Vector2f* pointer;
    s32 isPointerOn;
    if (mIsEnabled) {
        sead::Controller* controller = mController;
        if (controller && controller->isConnected()) {
            s32 padBitNum = mBase.mPadBitNum;
            s32 hold = 0;
            u32 controllerHold = mController->mBase.mPadHold;
            for (s32 i = 0; padBitNum > i; i++) {
                if ((s32)(controllerHold & lsl(1, mPadBits[i])) != 0) hold |= lsl(1, i);
            }
            mBase.mPadHold = hold;
            sead::ControllerBase* base = &mController->mBase;
            mBase.mLeftStick.x = base->mLeftStick.x;
            mBase.mLeftStick.y = base->mLeftStick.y;
            mBase.mRightStick.x = base->mRightStick.x;
            mBase.mRightStick.y = base->mRightStick.y;
            sead::Controller* controller2 = mController;
            mBase.mLeftAnalogTrigger = base->mLeftAnalogTrigger;
            mBase.mRightAnalogTrigger = base->mRightAnalogTrigger;
            s32 touchKeyBit = mBase.mTouchKeyBit;
            if (touchKeyBit < 0) {
                isTouchKeyHold = 0;
                pointer = &controller2->mBase.mPointer;
                if ((s32)(base->mPointerFlag & 1) == 0) goto L3A_1;
            } else if ((s32)(mBase.mPadHold & lsl(1, touchKeyBit)) != 0) {
                isTouchKeyHold = 1;
                pointer = &controller2->mBase.mPointer;
                if ((s32)(base->mPointerFlag & 1) == 0) goto L3A_1;
            } else {
                isTouchKeyHold = 0;
                pointer = &controller2->mBase.mPointer;
                if ((s32)(base->mPointerFlag & 1) == 0) goto L3A_1;
            }
            isPointerOn = 1;
            goto L3B;
        L3A_1:;
            isPointerOn = 0;
        L3B:;
            mBase.setPointerWithBound(isPointerOn, isTouchKeyHold, *pointer);
            s32 padBitNum2 = mBase.mPadBitNum;
            s32 prevWrapperHold = 0;
            for (s32 j = 0; padBitNum2 > j; j++) {
                if ((s32)(prevHold & lsl(1, mPadBits[j])) != 0) prevWrapperHold |= lsl(1, j);
            }
            mBase.updateDerivativeParams(prevWrapperHold, prevPointerOn);
            goto L53;
        }
    }
    setIdle_();
L53:;
    if (!isIdle()) {
        mBase.mIdleFrame = 0;
    } else {
        mBase.mIdleFrame++;
    }
}

bool sead::ControllerWrapper::isIdle()
{
    return mBase.isIdle();
}

sead::ControllerWrapper::ControllerWrapper()
    : mBase(0x1C, -1, -1, 0xF)
{
    mController = NULL;
    mIsEnabled = true;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    memcpy((void*)mPadBits, (void*)cDefaultPadBits, 0x1C);
}

sead::ControllerWrapper::~ControllerWrapper()
{
    sead::Controller* controller = mController;
    if (controller) {
        ((sead::ListNode*)((u8*)this + controller->mWrappersOffset))->erase();
        controller->mWrappers.mCount--;
        mController = NULL;
    }
}

bool sead::ControllerBase::isIdle()
{
    return (s32)mPadHold == 0 && (s32)(mPointerFlag & 1) == 0 && mLeftStick.x == sead::Vector2f::zero.x && mLeftStick.y == sead::Vector2f::zero.y && mRightStick.x == sead::Vector2f::zero.x && mRightStick.y == sead::Vector2f::zero.y && mLeftAnalogTrigger == 0.0f && mRightAnalogTrigger == 0.0f ? 1 : 0;
}
