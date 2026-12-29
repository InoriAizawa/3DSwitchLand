#include "Library/Nw/ResFloatCurveSegment.hpp"

#include "Library/Math/Ceil.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/Hermite128Key.hpp"
#include "Library/Nw/Hermite48Key.hpp"
#include "Library/Nw/IntStep16Key.hpp"
#include "Library/Nw/IntStep32Key.hpp"
#include "Library/Nw/IntStep64Key.hpp"
#include "Library/Nw/ResFloatSegment.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StepLinear64Key.hpp"
#include "Library/Nw/UnifiedHermite48Key.hpp"
#include "Library/Nw/UnifiedHermite96Key.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::snd::internal::MoveValue::MoveValue()
{
    mOrigin = 0.0f;
    mTarget = 0.0f;
    mFrame = 0;
    mCounter = 0;
}

s32 nw::anim::IntStep16Segment::calcStep(f32 frame)
{
    u8 prevFrame;
    u8 nextFrame;
    nw::anim::IntStep16Key* key = &mKeys[0];
    if (mKeys[0].mFrame <= (u32)toUInt(frame)) {
        u16 keyNum = mKeyNum;
        s32 lastKeyBase = (s32)((u8*)this + keyNum * 2);
        key = (nw::anim::IntStep16Key*)(lastKeyBase + 6);
        if (field<u8>(lastKeyBase, 0x6) > (u32)toUInt(frame)) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 2);
            key = (nw::anim::IntStep16Key*)(guess + 8);
            if (field<u8>(guess, 0x8) <= (u32)toUInt(frame)) {
                do {
                    nextFrame = field<u8>(key, 0x2);
                    key = (nw::anim::IntStep16Key*)((u8*)key + 0x2);
                } while (nextFrame <= (u32)toUInt(frame));
                key = (nw::anim::IntStep16Key*)((u8*)key + -0x2);
            } else {
                do {
                    prevFrame = field<u8>(key, -0x2);
                    key = (nw::anim::IntStep16Key*)((u8*)key + -0x2);
                } while (prevFrame > (u32)toUInt(frame));
            }
        }
    }
    return key->mValue;
}

s32 nw::anim::IntStep32Segment::calcStep(f32 frame)
{
    u16 prevFrame;
    u16 nextFrame;
    nw::anim::IntStep32Key* key = &mKeys[0];
    if (mKeys[0].mFrame <= (u32)toUInt(frame)) {
        u16 keyNum = mKeyNum;
        s32 lastKeyBase = (s32)((u8*)this + keyNum * 4);
        key = (nw::anim::IntStep32Key*)(lastKeyBase + 4);
        if (field<u16>(lastKeyBase, 0x4) > (u32)toUInt(frame)) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 4);
            key = (nw::anim::IntStep32Key*)(guess + 8);
            if (field<u16>(guess, 0x8) <= (u32)toUInt(frame)) {
                do {
                    nextFrame = field<u16>(key, 0x4);
                    key = (nw::anim::IntStep32Key*)((u8*)key + 0x4);
                } while (nextFrame <= (u32)toUInt(frame));
                key = (nw::anim::IntStep32Key*)((u8*)key + -0x4);
            } else {
                do {
                    prevFrame = field<u16>(key, -0x4);
                    key = (nw::anim::IntStep32Key*)((u8*)key + -0x4);
                } while (prevFrame > (u32)toUInt(frame));
            }
        }
    }
    return key->mValue;
}

s32 nw::anim::IntStep64Segment::calcStep(f32 frame)
{
    nw::anim::IntStep64Key* key = &mKeys[0];
    if (!(mKeys[0].mFrame > frame)) {
        u16 keyNum = mKeyNum;
        key = (nw::anim::IntStep64Key*)((u8*)this + keyNum * 8);
        if (!(key->mFrame <= frame)) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 8);
            key = (nw::anim::IntStep64Key*)(guess + 8);
            if (!(field<f32>(guess, 0x8) > frame)) {
                do {
                    key = (nw::anim::IntStep64Key*)((u8*)key + 0x8);
                } while (key->mFrame <= frame);
                key = (nw::anim::IntStep64Key*)((u8*)key + -0x8);
            } else {
                do {
                    key = (nw::anim::IntStep64Key*)((u8*)key + -0x8);
                } while (key->mFrame > frame);
            }
        }
    }
    return key->mValue;
}

f32 nw::anim::StepLinear32Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    u32 prevKey;
    u32 nextKey;
    u32* key = &mKeys[0];
    s32 keyFrame = toUInt(floorF(frame / mFrameScale + 0.5f));
    if ((mKeys[0] & 0xFFF) <= (u32)keyFrame) {
        u16 keyNum = mKeyNum;
        s32 lastKeyBase = (s32)((u8*)this + keyNum * 4);
        key = (u32*)(lastKeyBase + 16);
        if ((u32)(field<s32>(lastKeyBase, 0x10) & 0xFFF) > (u32)keyFrame) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 4);
            key = (u32*)(guess + 0x14);
            if ((u32)(field<s32>(guess, 0x14) & 0xFFF) <= (u32)keyFrame) {
                do {
                    nextKey = key[1];
                    key = &key[1];
                } while ((nextKey & 0xFFF) <= (u32)keyFrame);
                key = &key[-1];
            } else {
                do {
                    prevKey = key[-1];
                    key = &key[-1];
                } while ((prevKey & 0xFFF) > (u32)keyFrame);
            }
        }
    }
    return mValueOffset + (f32)(u32)(*key >> 0xC) * mValueScale;
}

f32 nw::anim::StepLinear64Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::StepLinear64Key* key = &mKeys[0];
    if (!(mKeys[0].mFrame > frame)) {
        u16 keyNum = mKeyNum;
        key = (nw::anim::StepLinear64Key*)((u8*)this + keyNum * 8);
        if (!(key->mFrame <= frame)) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 8);
            key = (nw::anim::StepLinear64Key*)(guess + 8);
            if (!(field<f32>(guess, 0x8) > frame)) {
                do {
                    key = (nw::anim::StepLinear64Key*)((u8*)key + 0x8);
                } while (key->mFrame <= frame);
                key = (nw::anim::StepLinear64Key*)((u8*)key + -0x8);
            } else {
                do {
                    key = (nw::anim::StepLinear64Key*)((u8*)key + -0x8);
                } while (key->mFrame > frame);
            }
        }
    }
    return key->mValue;
}

f32 nw::anim::UnifiedHermite32Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite32Key* key = findKey(frame);
    return mValueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * mValueScale;
}

f32 nw::anim::UnifiedHermite48Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite48Key* key = findKey(frame);
    return mValueOffset + (f32)(u32)key->mValue * mValueScale;
}

f32 nw::anim::UnifiedHermite96Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite96Key* key = findKey(frame);
    return key->mValue;
}

f32 nw::anim::Hermite48Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite48Key* key = findKey(frame);
    return mValueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * mValueScale;
}

f32 nw::anim::Hermite64Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite64Key* key = findKey(frame);
    return mValueOffset + (f32)(u32)(key->mFrameAndValue >> 0xC) * mValueScale;
}

f32 nw::anim::Hermite128Segment::calcStep(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite128Key* key = &mKeys[0];
    if (!(mKeys[0].mFrame > frame)) {
        u16 keyNum = mKeyNum;
        key = (nw::anim::Hermite128Key*)((u8*)this + keyNum * 16 - 0x8);
        if (!(key->mFrame <= frame)) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 16);
            key = (nw::anim::Hermite128Key*)(guess + 8);
            if (!(field<f32>(guess, 0x8) > frame)) {
                do {
                    key = (nw::anim::Hermite128Key*)((u8*)key + 0x10);
                } while (key->mFrame <= frame);
                key = (nw::anim::Hermite128Key*)((u8*)key + -0x10);
            } else {
                do {
                    key = (nw::anim::Hermite128Key*)((u8*)key + -0x10);
                } while (key->mFrame > frame);
            }
        }
    }
    return key->mValue;
}

f32 nw::anim::StepLinear32Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    u32 prevKey;
    u32 nextKey;
    f32 frameScale = mFrameScale;
    f32 scaledFrame = floorF(frame / frameScale + 0.5f);
    u32* key = &mKeys[0];
    u16 keyNum = mKeyNum;
    s32 searchFrame = toUInt(scaledFrame);
    s32 lastKeyBase = (s32)((u8*)this + keyNum * 4);
    if ((mKeys[0] & 0xFFF) <= (u32)searchFrame) {
        key = (u32*)(lastKeyBase + 16);
        if ((u32)(field<s32>(lastKeyBase, 0x10) & 0xFFF) > (u32)searchFrame) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 4);
            key = (u32*)(guess + 0x14);
            if ((u32)(field<s32>(guess, 0x14) & 0xFFF) <= (u32)searchFrame) {
                do {
                    nextKey = key[1];
                    key = &key[1];
                } while ((nextKey & 0xFFF) <= (u32)searchFrame);
                key = &key[-1];
            } else {
                do {
                    prevKey = key[-1];
                    key = &key[-1];
                } while ((prevKey & 0xFFF) > (u32)searchFrame);
            }
        }
    }
    u32 keyData = *key;
    f32 x4 = frameScale * (f32)(u32)(keyData & 0xFFF);
    if (x4 == frame || (u32)(s32)key == (u32)(lastKeyBase + 16)) return mValueOffset + (f32)(u32)(keyData >> 0xC) * mValueScale;
    u32 nextKeyData = key[1];
    f32 valueScale = mValueScale;
    f32 rate = (frame - x4) / (frameScale * (f32)(u32)(nextKeyData & 0xFFF) - x4);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(keyData >> 0xC) * valueScale) * (1.0f - rate) + (valueOffset + (f32)(u32)(nextKeyData >> 0xC) * valueScale) * rate;
}

f32 nw::anim::StepLinear64Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    u16 keyNum = mKeyNum;
    nw::anim::StepLinear64Key* key = &mKeys[0];
    s32 lastKey = (s32)((u8*)this + keyNum * 8);
    if (!(mKeys[0].mFrame > frame)) {
        key = (nw::anim::StepLinear64Key*)lastKey;
        if (!(field<f32>(lastKey, 0x0) <= frame)) {
            s32 guess = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 8);
            key = (nw::anim::StepLinear64Key*)(guess + 8);
            if (!(field<f32>(guess, 0x8) > frame)) {
                do {
                    key = (nw::anim::StepLinear64Key*)((u8*)key + 0x8);
                } while (key->mFrame <= frame);
                key = (nw::anim::StepLinear64Key*)((u8*)key + -0x8);
            } else {
                do {
                    key = (nw::anim::StepLinear64Key*)((u8*)key + -0x8);
                } while (key->mFrame > frame);
            }
        }
    }
    f32 keyFrame = key->mFrame;
    if (keyFrame == frame || (u32)(s32)key == (u32)lastKey) return key->mValue;
    f32 rate = (frame - keyFrame) / (field<f32>(key, 0x8) - keyFrame);
    return key->mValue * (1.0f - rate) + field<f32>(key, 0xC) * rate;
}

f32 nw::anim::UnifiedHermite32Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite32Key* key = findKey(frame);
    f32 frameScale = mFrameScale;
    s32 lastKey = (s32)((u8*)this + mKeyNum * 4 + 0x10);
    f32 x4 = frameScale * (f32)(u32)key->mFrame;
    if (x4 == frame || (u32)(s32)key == (u32)lastKey) return mValueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * mValueScale;
    f32 valueScale = mValueScale;
    f32 rate = (frame - x4) / (frameScale * (f32)(u32)field<u8>(key, 0x4) - x4);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * valueScale) * (1.0f - rate) + (valueOffset + (f32)(u32)(field<u8>(key, 0x5) + ((field<u8>(key, 0x6) & 0xF) << 8)) * valueScale) * rate;
}

f32 nw::anim::UnifiedHermite48Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite48Key* key = findKey(frame);
    f32 frameScale = mFrameScale;
    u16 keyNum = mKeyNum;
    f32 x4 = frameScale * ((f32)(u32)key->mFrame * 0.03125f);
    if (x4 == frame || (u32)(s32)key == (u32)(s32)((u8*)this + keyNum * 6 + 0xE)) return mValueOffset + (f32)(u32)key->mValue * mValueScale;
    f32 valueScale = mValueScale;
    f32 rate = (frame - x4) / (frameScale * ((f32)(u32)field<u16>(key, 0x6) * 0.03125f) - x4);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)key->mValue * valueScale) * (1.0f - rate) + (valueOffset + (f32)(u32)field<u16>(key, 0x8) * valueScale) * rate;
}

f32 nw::anim::UnifiedHermite96Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite96Key* key = findKey(frame);
    f32 keyFrame = key->mFrame;
    u16 keyNum = mKeyNum;
    if (keyFrame == frame || (u32)(s32)key == (u32)(s32)((u8*)this + keyNum * 12 - 0x4)) return key->mValue;
    f32 rate = (frame - keyFrame) / (field<f32>(key, 0xC) - keyFrame);
    return key->mValue * (1.0f - rate) + field<f32>(key, 0x10) * rate;
}

f32 nw::anim::Hermite48Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite48Key* key = findKey(frame);
    f32 frameScale = mFrameScale;
    u16 keyNum = mKeyNum;
    f32 x4 = frameScale * (f32)(u32)key->mFrame;
    if (x4 == frame || (u32)(s32)key == (u32)(s32)((u8*)this + keyNum * 6 + 0xE)) return mValueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * mValueScale;
    f32 valueScale = mValueScale;
    f32 rate = (frame - x4) / (frameScale * (f32)(u32)field<u8>(key, 0x6) - x4);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * valueScale) * (1.0f - rate) + (valueOffset + (f32)(u32)(field<u8>(key, 0x7) + (field<u8>(key, 0x8) << 8)) * valueScale) * rate;
}

f32 nw::anim::Hermite64Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite64Key* key = findKey(frame);
    f32 frameScale = mFrameScale;
    s32 lastKey = (s32)((u8*)this + mKeyNum * 8 + 0xC);
    u32 frameAndValue = key->mFrameAndValue;
    f32 x4 = frameScale * (f32)(u32)(frameAndValue & 0xFFF);
    if (x4 == frame || (u32)(s32)key == (u32)lastKey) return mValueOffset + (f32)(u32)(frameAndValue >> 0xC) * mValueScale;
    s32 nextFrameAndValue = field<s32>(key, 0x8);
    f32 valueScale = mValueScale;
    f32 rate = (frame - x4) / (frameScale * (f32)(u32)(nextFrameAndValue & 0xFFF) - x4);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale) * (1.0f - rate) + (valueOffset + (f32)(u32)((u32)nextFrameAndValue >> 0xC) * valueScale) * rate;
}

f32 nw::anim::Hermite128Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite128Key* key = &mKeys[0];
    nw::anim::Hermite128Key* last = &key[mKeyNum - 1];
    if (!(key->mFrame > frame)) {
        key = last;
        if (!(last->mFrame <= frame)) {
            key = &mKeys[toUInt(mInverseDuration * ((f32)(mKeyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key++;
                } while (key->mFrame <= frame);
                key--;
            } else {
                do {
                    key--;
                } while (key->mFrame > frame);
            }
        }
    }
    if (key->mFrame == frame || key == last) return key->mValue;
    f32 rate = (frame - key->mFrame) / (key[1].mFrame - key->mFrame);
    return key->mValue * (1.0f - rate) + key[1].mValue * rate;
}

f32 nw::anim::UnifiedHermite32Segment::calcHermite(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite32Key* key = findKey(frame);
    f32 frameScale = mFrameScale;
    s32 lastKey = (s32)((u8*)this + mKeyNum * 4 + 0x10);
    f32 x4 = frameScale * (f32)(u32)key->mFrame;
    if (x4 == frame || (u32)(s32)key == (u32)lastKey) return mValueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * mValueScale;
    u8 valueHighSlopeLow = key->mValueHighSlopeLow;
    f32 valueOffset = mValueOffset;
    u8 nextValueHighSlopeLow = field<u8>(key, 0x6);
    f32 valueScale = mValueScale;
    return nw::anim::interpolateHermite(valueOffset + (f32)(u32)(key->mValueLow + ((valueHighSlopeLow & 0xF) << 8)) * valueScale, (f32)(s32)((key->mSlopeHigh << 4) + (valueHighSlopeLow >> 4)) * 0.03125f, valueOffset + (f32)(u32)(field<u8>(key, 0x5) + ((nextValueHighSlopeLow & 0xF) << 8)) * valueScale, (f32)(s32)((field<s8>(key, 0x7) << 4) + (nextValueHighSlopeLow >> 4)) * 0.03125f, frame - x4, frameScale * (f32)(u32)field<u8>(key, 0x4) - x4);
}

f32 nw::anim::UnifiedHermite48Segment::calcHermite(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite48Key* key = findKey(frame);
    f32 frameScale = mFrameScale;
    u16 keyNum = mKeyNum;
    f32 x4 = frameScale * ((f32)(u32)key->mFrame * 0.03125f);
    if (x4 == frame || (u32)(s32)key == (u32)(s32)((u8*)this + keyNum * 6 + 0xE)) return mValueOffset + (f32)(u32)key->mValue * mValueScale;
    f32 valueOffset = mValueOffset;
    f32 valueScale = mValueScale;
    return nw::anim::interpolateHermite(valueOffset + (f32)(u32)key->mValue * valueScale, (f32)key->mSlope * 0.00390625f, valueOffset + (f32)(u32)field<u16>(key, 0x8) * valueScale, (f32)field<s16>(key, 0xA) * 0.00390625f, frame - x4, frameScale * ((f32)(u32)field<u16>(key, 0x6) * 0.03125f) - x4);
}

f32 nw::anim::UnifiedHermite96Segment::calcHermite(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::UnifiedHermite96Key* key = findKey(frame);
    f32 keyFrame = key->mFrame;
    u16 keyNum = mKeyNum;
    if (keyFrame != frame && (u32)(s32)key != (u32)(s32)((u8*)this + keyNum * 12 - 0x4)) return nw::anim::interpolateHermite(key->mValue, key->mSlope, field<f32>(key, 0x10), field<f32>(key, 0x14), frame - keyFrame, field<f32>(key, 0xC) - keyFrame);
    return key->mValue;
}

f32 nw::anim::Hermite48Segment::calcHermite(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite48Key* key = findKey(frame);
    f32 frameScale = mFrameScale;
    u16 keyNum = mKeyNum;
    f32 x4 = frameScale * (f32)(u32)key->mFrame;
    if (x4 == frame || (u32)(s32)key == (u32)(s32)((u8*)this + keyNum * 6 + 0xE)) return mValueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * mValueScale;
    f32 valueOffset = mValueOffset;
    f32 valueScale = mValueScale;
    return nw::anim::interpolateHermite(valueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * valueScale, (f32)(s32)((key->mOutSlopeHigh << 4) + (key->mSlopeMiddle >> 4)) * 0.03125f, valueOffset + (f32)(u32)(field<u8>(key, 0x7) + (field<u8>(key, 0x8) << 8)) * valueScale, (f32)(field<u8>(key, 0x9) + ((s8)(field<u8>(key, 0xA) << 4) << 4)) * 0.03125f, frame - x4, frameScale * (f32)(u32)field<u8>(key, 0x6) - x4);
}

f32 nw::anim::Hermite64Segment::calcHermite(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite64Key* key = findKey(frame);
    u32 frameAndValue = key->mFrameAndValue;
    f32 frameScale = mFrameScale;
    s32 lastKey = (s32)((u8*)this + mKeyNum * 8 + 0xC);
    f32 x4 = frameScale * (f32)(u32)(frameAndValue & 0xFFF);
    if (x4 == frame || (u32)(s32)key == (u32)lastKey) return mValueOffset + (f32)(u32)(frameAndValue >> 0xC) * mValueScale;
    s32 nextFrameAndValue = field<s32>(key, 0x8);
    f32 valueOffset = mValueOffset;
    f32 valueScale = mValueScale;
    return nw::anim::interpolateHermite(valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale, (f32)key->mOutSlope * 0.00390625f, valueOffset + (f32)(u32)((u32)nextFrameAndValue >> 0xC) * valueScale, (f32)field<s16>(key, 0xC) * 0.00390625f, frame - x4, frameScale * (f32)(u32)(nextFrameAndValue & 0xFFF) - x4);
}

f32 nw::anim::Hermite128Segment::calcHermite(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite128Key* key = &mKeys[0];
    nw::anim::Hermite128Key* last = &key[mKeyNum - 1];
    if (!(key->mFrame > frame)) {
        key = last;
        if (!(last->mFrame <= frame)) {
            key = &mKeys[toUInt(mInverseDuration * ((f32)(mKeyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key++;
                } while (key->mFrame <= frame);
                key--;
            } else {
                do {
                    key--;
                } while (key->mFrame > frame);
            }
        }
    }
    if (key->mFrame == frame || key == last) return key->mValue;
    return nw::anim::interpolateHermite(key->mValue, key->mOutSlope, key[1].mValue, key[1].mInSlope, frame - key->mFrame, key[1].mFrame - key->mFrame);
}

f32 nw::font::WideTextWriter::adjustCursor(f32* originX, f32* originY, u16* string, s32 length)
{
    nw::ut::Rect rect;
    f32 left;
    f32 top;
    f32 cursorX;
    f32 cursorY;
    f32 width = 0.0f;
    f32 height = 0.0f;
    s32 originAndAlign = 0x333 & mDrawFlags;
    s32 v2 = originAndAlign;
    s32 v3 = 0x300;
    if (v2 != v3) {
        v2 = originAndAlign;
        v3 = 0;
    }
    if (v2 != v3) {
        rect.mLeft = 0.0f;
        rect.mTop = 0.0f;
        rect.mRight = 0.0f;
        rect.mBottom = 0.0f;
        calcStringRect(&rect, string, length);
        width = rect.mLeft + rect.mRight;
        height = rect.mTop + rect.mBottom;
    }
    s32 horizontalOrigin = mDrawFlags & 0x30;
    if (horizontalOrigin != 16) {
        if (horizontalOrigin != 32) goto L2F;
        left = *originX - width;
    } else {
        f32 halfWidth = ceilF(width * 0.5f);
        left = *originX - halfWidth;
    }
    *originX = left;
L2F:;
    s32 verticalOrigin = mDrawFlags & 0x300;
    if (verticalOrigin != 0x100) {
        if (verticalOrigin != 0x200) goto L3D;
        top = *originY - height;
    } else {
        f32 halfHeight = ceilF(height * 0.5f);
        top = *originY - halfHeight;
    }
    *originY = top;
L3D:;
    s32 textAlign = mDrawFlags & 3;
    if (textAlign != 1) {
        if (textAlign != 2) {
            cursorX = *originX;
        } else {
            f32 lineWidth = calcLineWidth(string, length, string);
            cursorX = *originX + (width - lineWidth);
        }
        mCursorX = cursorX;
    } else {
        f32 centeredLineWidth = calcLineWidth(string, length, string);
        f32 halfWidth2 = ceilF(width * 0.5f);
        f32 halfLineWidth = ceilF(centeredLineWidth * 0.5f);
        mCursorX = *originX + (halfWidth2 - halfLineWidth);
    }
    if ((s32)(0x300 & ~mDrawFlags) == 0) {
        cursorY = *originY;
    } else {
        f32 fontAscent_ = getFontAscent();
        cursorY = fontAscent_ + *originY;
    }
    mCursorY = cursorY;
    return width;
}

// The width of the first line, measured with a copy of the writer.
f32 nw::font::WideTextWriter::calcLineWidth(u16* string, s32 length, u16* a3)
{
    s32 writer[25];
    s32 b2c[7];
    u16* stringPos;
    field<s32>(b2c, 0x18) = (s32)this;
    stringPos = string;
    field<f32>(b2c, 0x0) = 0.0f;
    field<f32>(b2c, 0x4) = 0.0f;
    field<f32>(b2c, 0x8) = 0.0f;
    field<f32>(b2c, 0xC) = 0.0f;
    memcpy(((nw::font::WideTextWriter*)writer), this, 0x64);
    ((nw::font::WideTextWriter*)writer)->mCursorX = 0.0f;
    ((nw::font::WideTextWriter*)writer)->mCursorY = 0.0f;
    ((nw::font::WideTextWriter*)writer)->calcLineRect((nw::ut::Rect*)b2c, &stringPos, length);
    return field<f32>(b2c, 0x8) - field<f32>(b2c, 0x0);
}
