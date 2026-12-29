#include "Library/Crt/MathF.hpp"

#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Crt/WideString.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveAction.hpp"
#include "Library/Nn/Lut.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern const u32 data_003C2CA8[];

alNerveFunction::NerveActionCollector::NerveActionCollector()
{
    mActionNum = 0;
    mFirstAction = NULL;
    mLastAction = NULL;
    sNerveActionCollector = this;
}

void __aeabi_atexit()
{

}

WalkerStateWanderParam::WalkerStateWanderParam()
    : mWalkActionName("Walk"), mWaitActionName("Wait")
{
    mWalkAccel = 0.4f;
    mTurnSpeedDegree = 6.0f;
    mNearTargetDistance = 20.0f;
    mWaitTime = 0x3C;
    mWalkTime = 0x3C;
}

WalkerStateChaseParam::WalkerStateChaseParam()
    : mChaseActionName("Run"), mEndActionName("Wait")
{
    mChaseAccel = 2.0f;
    mChaseTimeOutOfSight = 0x41;
    mChaseTimeMax = 0x96;
    mTurnSpeedDegree = 4.0f;
    mEndTime = 0xF;
    mIsEndless = false;
    mIsEndByStatue = false;
}

WalkerStateParam::WalkerStateParam()
{
    mGravity = 1.0f;
    mAirFriction = 0.99f;
    mGroundFriction = 0.93f;
    mFindDistance = 500.0f;
    mSightDistance = 1000.0f;
    mSightDegreeH = 80.0f;
    mSightDegreeV = 40.0f;
    mFallCheckDistance = 150.0f;
}

nngx::Lut* nngx::getBoundLut(s32 index)
{
    if ((u32)index < 32) {
        nngx::TextureNode* boundLuts = sTextureState->mBoundLuts[index];
        if (boundLuts) return (nngx::Lut*)boundLuts->mObject;
    }
    return NULL;
}

void nngx::writeRegisters(s32 firstRegister, s32 count, void* values)
{
    u32* sCommandPointer2 = sCommandPointer;
    u32* sCommandBufferEnd2 = sCommandBufferEnd;
    if (&sCommandPointer2[(count & ~1) + ((u32)count >> 7) * 2 + 2] >= sCommandBufferEnd2) {
        sCommandPointer = sCommandBufferEnd2;
        return;
    }
    s32 written = 0;
    if (count != 0) {
        s32 v2 = written + (s32)(s32)0xFFF00000;
        do {
            s32 block = (s32)((u8*)values + written * 4);
            s32 blockNum = count - written;
            s32 firstValue = field<s32>(block, 0x0);
            s32 restValues = block + 4;
            if ((u32)blockNum > 128) blockNum = 128;
            *sCommandPointer2 = firstValue;
            s32 pairNum = (u32)blockNum >> 1;
            sCommandPointer2[1] = v2 + (blockNum << 0x14) | firstRegister + written | (s32)0x800F0000;
            sCommandPointer2 = &sCommandPointer2[2];
            if ((u32)pairNum <= 0x7FFFFFFF) {
                s32 v8 = pairNum << 1;
                if (v8 > 0) {
                    s32 v9 = restValues - 4;
                    u32* p = &sCommandPointer2[-1];
                    s32 v10 = v8 >> 1;
                    do {
                        v10--;
                        p[1] = field<s32>(v9, 0x4);
                        s32 v11 = field<s32>(v9, 0x8);
                        v9 += 8;
                        p[2] = v11;
                        p = &p[2];
                    } while (v10 != 0);
                    sCommandPointer2 = &sCommandPointer2[pairNum * 2];
                }
            } else {
                do {
                    u32* p2 = &sCommandPointer2[1];
                    *sCommandPointer2 = field<s32>(restValues, 0x0);
                    s32 v12 = field<s32>(restValues, 0x4);
                    pairNum--;
                    sCommandPointer2 = &sCommandPointer2[2];
                    restValues += 8;
                    *p2 = v12;
                } while (pairNum != 0);
            }
            written += 128;
        } while ((u32)written < (u32)count);
    }
    sCommandPointer = sCommandPointer2;
}

// Writes with an empty byte mask, so that no register changes.
void nngx::addDummyCommand(s32 firstRegister, s32 count)
{
    u32* sCommandPointer2 = sCommandPointer;
    u32* sCommandBufferEnd2 = sCommandBufferEnd;
    if (&sCommandPointer2[count + 2] < sCommandBufferEnd2) {
        if (count != 0) {
            s32 paddedNum = count - 1;
            *sCommandPointer2 = 0;
            sCommandPointer2[1] = firstRegister | paddedNum << 0x14;
            if ((paddedNum & 1) != 0) paddedNum++;
            sCommandPointer = &sCommandPointer2[2];
            sCommandPointer = &sCommandPointer2[paddedNum + 2];
        }
    } else {
        sCommandPointer = sCommandBufferEnd2;
    }
}

// Brings an angle into the range that the sine and cosine series are made for, and tells the quadrant.
f32 reduceAngleF(s32* outQuadrant, s32 bits, f32 angle)
{
    if ((u32)(bits << 1) >= 0xFF000000) {                                // infinity or not a number
        *outQuadrant = -1;
        return angle;
    }
    // The table holds the binary digits of 2 / pi: three words of them, from where the angle's exponent says.
    u32 mantissa = 0x80000000 | bits << 8;
    s32 exponent = (((u32)bits << 1) >> 24) - 0x78;
    s32 shift = exponent & 31;
    const u32* digits = &data_003C2CA8[exponent >> 5];
    u32 first = digits[0] << shift | (shift ? digits[1] >> (32 - shift) : 0);
    u32 second = digits[1] << shift | (shift ? digits[2] >> (32 - shift) : 0);
    u32 third = digits[2] << shift | (shift ? digits[3] >> (32 - shift) : 0);
    u64 low = (u64)second * mantissa + ((u64)third * mantissa >> 32);
    u64 high = (u64)first * mantissa + (low >> 32);
    u32 quadrant = ((u32)(high >> 32) + 0x20) >> 6;
    *outQuadrant = quadrant;
    f32 upper = (f32)(s32)((u32)(high >> 32) << 26 | (u32)high >> 19 << 13);
    f32 middle = (f32)((u32)high << 13) * 1.9073486e-6f;
    f32 rest = (f32)(u32)low * 3.637979e-12f;
    f32 rounded = flt((u32)(::bits(upper + middle + rest) + 0x800) >> 12 << 12);
    rest = rest - (rounded - upper - middle);
    f32 result = rounded * 1.12649703e-13f + rest * 3.6572953e-10f + rounded * 3.6561687e-10f;
    if (bits < 0) {
        *outQuadrant = 0x10000000 - quadrant;
        return -result;
    }
    return result;
}

f32 underflowF()
{
    return 2.524355e-29f * 2.524355e-29f;
}

s32 classifyFloat(s32 bits)
{
    s32 kind = bits * 0x200;
    if (kind != 0) kind = 4;
    s32 v2 = (u32)(bits << 1) >> 0x17 & 1;
    s32 exponent = (u32)(bits << 1) >> 0x18;
    if (exponent != 0) kind |= 1;
    if (((s32)0xFF000000 & ~(bits << 1)) == 0) kind |= 2;
    if (kind == 1) kind = 5;
    return kind;
}

s32 getErrno()
{
    s32* errnoAddress = getErrnoAddress();
    return *errnoAddress;
}

void setErrno(s32 value)
{
    *getErrnoAddress() = value;
}
