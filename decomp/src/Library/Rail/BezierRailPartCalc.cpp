#include "Library/Rail/BezierRailPartCalc.hpp"

#include "Library/Clipping/ViewFrustum.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/Layout.hpp"
#include "Library/Nw/Pane.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::BezierRailPart::calcEnd(sead::Vector3f* pos)
{
    pos->setAdd(mStart, mCoefficient1);
    pos->setAdd(*pos, mCoefficient2);
    pos->setAdd(*pos, mCoefficient3);
}

void al::BezierRailPart::getStart(sead::Vector3f* pos)
{
    pos->x = mStart.x;
    pos->y = mStart.y;
    pos->z = mStart.z;
}

void al::BezierRailPart::calcVelocity(sead::Vector3f* velocity, f32 rate)
{
    velocity->setMulAdd(rate * 2.0f, mCoefficient2, mCoefficient1);
    velocity->setMulAdd(rate * 3.0f * rate, mCoefficient3, *velocity);
}

f32 al::BezierRailPart::calcRate(f32 distance)
{
    sead::Vector3f velocity;
    f32 rate = distance / mLength;
    f32 firstLength = calcLength(0xA, 0.0f, rate);
    f32 curLength = firstLength;
    f32 error = distance - firstLength;
    if (!(error > 0.0f)) error = -error;
    if (error > 0.01f) {
        for (s32 i = 0; i < 5; i++) {
            velocity.setMulAdd(rate * 2.0f, mCoefficient2, mCoefficient1);
            velocity.setMulAdd(rate * 3.0f * rate, mCoefficient3, velocity);
            f32 velocityX = velocity.x;
            f32 y = velocity.y;
            f32 z = velocity.z;
            f32 nextRate = (distance - curLength) / __builtin_sqrtf(velocityX * velocityX + y * y + z * z) + rate;
            if (nextRate < 0.0f) {
                nextRate = 0.0f;
            } else if (nextRate > 1.0f) {
                nextRate = 1.0f;
            }
            rate = nextRate;
            f32 newLength = calcLength(0xA, 0.0f, rate);
            curLength = newLength;
            f32 newError = distance - newLength;
            if (!(newError > 0.0f)) newError = -newError;
            if (newError <= 0.01f) return rate;
        }
        if (curLength < 0.0f || rate > 1.0f) {
            if (rate < 0.0f) {
                rate = 0.0f;
            } else if (rate > 1.0f) {
                rate = 1.0f;
            }
        }
    }
    return rate;
}

f32 al::BezierRailPart::calcSpeed(f32 rate)
{
    sead::Vector3f velocity;
    velocity.setMulAdd(rate * 2.0f, mCoefficient2, mCoefficient1);
    velocity.setMulAdd(rate * 3.0f * rate, mCoefficient3, velocity);
    f32 velocityX = velocity.x;
    f32 y = velocity.y;
    f32 z = velocity.z;
    return __builtin_sqrtf(velocityX * velocityX + y * y + z * z);
}

// Tries a point of the curve every few units; the result is the square of the smallest distance.
f32 al::BezierRailPart::calcNearestLength(f32* outLength, const sead::Vector3f& pos, f32 length, f32 interval)
{
    sead::Vector3f curvePos;
    f32 curLength = 0.0f;
    f32 minDistanceSq = 3.40282347e38f;
    f32 nearestLength = -1.0f;
    while (curLength < length) {
        f32 rate = calcRate(curLength);
        curvePos.setMulAdd(rate, mCoefficient1, mStart);
        curvePos.setMulAdd(rate * rate, mCoefficient2, curvePos);
        curvePos.setMulAdd(rate * rate * rate, mCoefficient3, curvePos);
        f32 diffX = curvePos.x - pos.x;
        f32 diffY = curvePos.y - pos.y;
        f32 diffZ = curvePos.z - pos.z;
        f32 distanceSq = diffX * diffX + diffY * diffY + diffZ * diffZ;
        f32 prevMinDistanceSq = minDistanceSq;
        if (distanceSq < prevMinDistanceSq) nearestLength = curLength;
        curLength += interval;
        if (distanceSq < prevMinDistanceSq) minDistanceSq = distanceSq;
    }
    *outLength = nearestLength;
    return minDistanceSq;
}

void al::BezierRailPart::calcPos(sead::Vector3f* pos, f32 rate)
{
    pos->setMulAdd(rate, mCoefficient1, mStart);
    pos->setMulAdd(rate * rate, mCoefficient2, *pos);
    pos->setMulAdd(rate * rate * rate, mCoefficient3, *pos);
}

bool al::isExistPaneImpl(al::LayoutActor* actor, const sead::SafeString& paneName)
{
    nw::lyt::Pane* rootPane = actor->mLayoutKeeper->mLayout->mRootPane;
    const char* p = paneName.cstr();
    s32 isExist = (s32)rootPane->findPaneByName(p, true);
    if (isExist != 0) isExist = 1;
    return isExist;
}
