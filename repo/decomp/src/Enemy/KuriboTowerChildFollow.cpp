#include "Enemy/KuriboTowerChildFollow.hpp"

#include "Enemy/KuriboTower.hpp"
#include "Enemy/KuriboTowerChild.hpp"
#include "Enemy/KuriboTowerStack.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003C2B30[];
extern f32 data_003C2BB0[];
extern f32 data_003C2BF0[];
extern f32 data_003C2C30[];

KuriboTowerChild* KuriboTower::getBottomChild()
{
    KuriboTowerStack* stack = mStack;
    return stack->mTopIndex + 1 > 0 ? stack->mChildren[0] : NULL;
}

void KuriboTowerChild::followLowerChild()
{
    KuriboTower* tower = mTower;
    if (tower && tower->getLowerChild(this)) {
        KuriboTower* tower2 = mTower;
        if (tower2) tower2 = (KuriboTower*)tower2->getLowerChild(this);
        sead::Vector3f* vector3f = &al::getTrans(tower2);
        f32 lowerX = vector3f->x;
        al::getTransPtr(this)->x = lowerX;
        KuriboTower* tower3 = mTower;
        if (tower3) tower3 = (KuriboTower*)tower3->getLowerChild(this);
        sead::Vector3f* vector3f2 = &al::getTrans(tower3);
        f32 lowerZ = vector3f2->z;
        al::getTransPtr(this)->z = lowerZ;
        if (mTower->isOnLowerChild(this)) {
            KuriboTower* tower4 = mTower;
            if (tower4) tower4 = (KuriboTower*)tower4->getLowerChild(this);
            sead::Vector3f* vector3f3 = &al::getTrans(tower4);
            f32 stackedY = vector3f3->y + 110.0f;
            al::getTransPtr(this)->y = stackedY;
            sead::Vector3f* velocity = &al::getVelocity(this);
            if (velocity->y < -8.0f) {
                al::getVelocity(this);
                al::getVelocityPtr(this)->y = 0.0f;
            }
        }
    }
}

void KuriboTowerChild::updateVelocity(WalkerStateParam* param)
{
    if ((!mTower->isBottom(this) || !al::isOnGround(this, 2)) && !mTower->isOnLowerChild(this)) {
        al::addVelocityToGravity(this, param->mGravity);
        al::scaleVelocity(this, param->mAirFriction);
    } else {
        al::addVelocityToGravity(this, 0.25f);
        al::scaleVelocity(this, param->mGroundFriction);
    }
    mTower->reflectAtWall(this);
}

struct Logarithm {
    f32 mHigh; // 0
    f32 mLow;  // 4
};

extern const Logarithm sLogarithms[] __asm__("data_003C2B30"); // 16 times the binary logarithm of 1 to 2, in steps of a 16th

// The first 12 binary digits: a product of two such numbers is exact.
static f32 firstDigits(f32 value)
{
    return flt((u32)(bits(value) + 0x800) >> 12 << 12);
}

static f32 withSignOf(f32 value, f32 sign)
{
    return flt((bits(sign) & 0x80000000) | (bits(value) & 0x7FFFFFFF));
}

// A result too large for a float. The product is made at run time, because it depends on how the processor rounds.
static f32 overflowF()
{
    volatile f32 huge = 1.5845633e29f;
    return huge * huge;
}

enum IntegerKind { cIntegerKind_None, cIntegerKind_Odd, cIntegerKind_Even };

static IntegerKind integerKindOf(f32 value)
{
    s32 raw = bits(value);
    s32 exponent = (u32)(raw << 1) >> 24;
    if (exponent < 0x7F) return cIntegerKind_None;
    if (exponent >= 0x97) return cIntegerKind_Even;
    s32 one = 1 << (0x96 - exponent);
    if ((raw & (one - 1)) != 0) return cIntegerKind_None;
    return (raw & one) != 0 ? cIntegerKind_Odd : cIntegerKind_Even;
}

// x is zero, infinite or not a number, or y is one of the last two.
static f32 powSpecialF(f32 x, f32 y)
{
    const s32 cInfinity = 0x7F800000, cMinusInfinity = 0xFF800000, cMinusZero = 0x80000000;
    s32 rawX = bits(x), rawY = bits(y);
    u32 sizeX = rawX & 0x7FFFFFFF, sizeY = rawY & 0x7FFFFFFF;
    bool isSignaling = sizeX - 0x7F800001 < 0x3FFFFF || sizeY - 0x7F800001 < 0x3FFFFF;
    if (!isSignaling && (rawX == 0x3F800000 || sizeY == 0)) return 1.0f;
    if (sizeX > cInfinity || sizeY > cInfinity) return x + y;

    bool isNegative = rawY < 0;
    if (rawX == cInfinity) return isNegative ? 0.0f : flt(cInfinity);
    bool isOdd = integerKindOf(y) == cIntegerKind_Odd;
    if (rawX == cMinusInfinity) {
        if (isNegative) return isOdd ? -0.0f : 0.0f;
        return isOdd ? flt(cMinusInfinity) : flt(cInfinity);
    }
    if (sizeX == 0) {
        if (!isNegative) return rawX == cMinusZero && isOdd ? -0.0f : 0.0f;
        setErrno(2);
        return rawX == cMinusZero && isOdd ? 1.0f / x : 1.0f / 0.0f;
    }

    // y is infinite.
    if (rawX == (s32)0xBF800000) return 1.0f;
    bool isLarge = sizeX >= 0x3F800000;
    return isLarge != isNegative ? flt(cInfinity) : 0.0f;
}

f32 powF(f32 x, f32 y)
{
    u32 sizeY = bits(y) << 1;                                            // without the sign
    u32 sizeX = bits(x) << 1;
    if (sizeY < 0x3E000000) {
        if (y != 0.0f) {
            y = flt((bits(y) & 0x80000000) | 0x1F800000);                // so small that it makes no difference how small
        } else if (sizeX != 0 && sizeX < 0xFF000000) {
            return 1.0f;
        }
    } else if (sizeY >= 0xFF000000) {
        return powSpecialF(x, y);
    } else if (sizeY >= 0xFE000000) {
        y = flt(bits(y) - 0x800000);                                     // half of it is large enough, too
    }
    if (sizeX == 0 || sizeX >= 0xFF000000) return powSpecialF(x, y);

    s32 exponentX = 0;
    if (sizeX < 0x1000000) {                                             // too small for a normal number
        x *= 134217728.0f;
        exponentX = -27;
    }
    f32 sign = 1.0f;
    if (bits(x) < 0) {
        x = -x;
        IntegerKind kind = integerKindOf(y);
        if (kind == cIntegerKind_None) {
            setErrno(1);
            return 0.0f / 0.0f;
        }
        if (kind == cIntegerKind_Odd) sign = -1.0f;
    }

    // 16 times the binary logarithm of x, in two parts.
    f32 high, low;
    s32 raw = bits(x);
    if ((u32)(raw - 0x3F7FF000) <= 0x2000) {                             // very close to 1
        f32 rest = (f64)x - 1.0;
        f32 series = -(rest * rest * (0.5f - rest * (0.33333334f - rest * 0.25f)));
        f32 product = rest * 23.085938f;
        f32 error = rest * -0.0028168466f + series * 23.08312f;
        high = firstDigits(product + error);
        low = product - high + error;
    } else {
        s32 index = (u32)(raw + 0x40000) >> 19 & 15;
        s32 exponent = ((u32)(raw + 0x40000) >> 23 & 0xFF) - 0x7F;
        f32 mantissa = flt(raw - (exponent << 23));
        f32 center = 1.0f + (f32)index * 0.0625f;
        exponent += exponentX;

        f32 sum = mantissa + center;
        f32 difference = mantissa - center;
        f32 sumHigh = firstDigits(sum);
        f32 sumLow = center - sumHigh + mantissa;
        f32 inverse = 1.0f / sum;
        f32 quotientHigh = firstDigits(difference * inverse);
        f32 quotientLow = (difference - quotientHigh * sumHigh - quotientHigh * sumLow) * inverse;
        f32 square = (quotientHigh + quotientLow) * (quotientHigh + quotientLow);
        f32 series = quotientLow + (0.33333334f + square * 0.20008275f) * square * (quotientHigh + quotientLow);
        f32 naturalHigh = firstDigits(quotientHigh + series);
        f32 naturalLow = quotientHigh - naturalHigh + series;

        f32 product = naturalHigh * 46.171875f;
        f32 error = naturalHigh * -0.0056336913f + naturalLow * 46.16624f;
        f32 restHigh = firstDigits(product + error);
        f32 restLow = product - restHigh + error;
        const Logarithm& logarithm = sLogarithms[index];
        f32 whole = (f32)(exponent * 16);
        high = firstDigits(restLow + logarithm.mLow + restHigh + logarithm.mHigh + whole);
        low = restLow - (high - whole - logarithm.mHigh - restHigh - logarithm.mLow);
    }

    // Times y: a number of 16ths and a small rest.
    f32 highY = firstDigits(y);
    f32 lowY = y - highY;
    f32 product = high * highY;
    f32 error = high * lowY + low * (highY + lowY);
    f32 powerHigh = firstDigits(product + error);
    f32 powerLow = product - powerHigh + error;
    f32 power = powerHigh + powerLow;
    s32 sixteenths = toInt((power < 0.0f ? -0.5f : 0.5f) + power);
    f32 rest = powerHigh - (f32)sixteenths + powerLow;
    f32 series = (0.0433217f + rest * (0.00093841227f + rest * 1.3551207e-5f)) * rest;
    s32 index = sixteenths & 15;
    f32 result = data_003C2BF0[index] + data_003C2C30[index] * series + data_003C2BB0[index];

    f32 exponent = (f32)(sixteenths >> 4);
    f32 size = flt(bits(exponent) & 0x7FFFFFFF);
    if (size < 126.0f) return flt(toUInt((exponent + 127.0f) * 8388608.0f)) * (sign * result);
    if (size < 192.0f) {
        // In two steps, because the power of two alone may be out of a float's range.
        s32 whole = toInt(exponent);
        s32 half = whole / 2;
        result = flt(half * 0x800000 + 0x3F800000) * (sign * result) * flt((whole - half) * 0x800000 + 0x3F800000);
        u32 resultSize = bits(result) << 1;
        if (resultSize != 0 && resultSize != 0xFF000000) {
            if (classifyFloat(bits(result)) == 4) underflowF();
            return result;
        }
        exponent = resultSize == 0 ? -1.0f : 1.0f;
    }
    setErrno(2);
    return withSignOf(exponent < 0.0f ? underflowF() : overflowF(), sign);
}

KuriboTowerChild* KuriboTower::getLowerChild(al::LiveActor* child)
{
    KuriboTowerStack* stack = mStack;
    s32 childNum = stack->mTopIndex + 1;
    for (s32 i = 1; childNum > i; i++) {
        if (stack->mChildren[i] == child) return (KuriboTowerChild*)field<s32>(stack, i * 4 - 0x4);
    }
    return NULL;
}
