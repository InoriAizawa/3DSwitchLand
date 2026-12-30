#include "Library/Math/VectorCalc.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/ActorAnimEnd.hpp"
#include "Library/LiveActor/ActorMatAnimExist.hpp"
#include "Library/LiveActor/ActorSensorTypeCheck.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimEnd.hpp"
#include "Library/Model/AnimPlayerMatIsEnd.hpp"
#include "Library/Rail/Rail.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimator.hpp"
#include "Player/PlayerModelHolderParts.hpp"
#include "Types.hpp"

void sead::Vector3f::setMul(const sead::Vector3f& a, f32 scale)
{
    f32 x2 = a.y * scale;
    f32 x3 = a.z * scale;
    x = a.x * scale;
    y = x2;
    z = x3;
}

void sead::Vector3f::setDiv(const sead::Vector3f& a, f32 divisor)
{
    f32 inverseDivisor = 1.0f / divisor;
    f32 x3 = a.y * inverseDivisor;
    f32 x4 = a.z * inverseDivisor;
    x = a.x * inverseDivisor;
    y = x3;
    z = x4;
}

void sead::Vector3f::setMulAdd(f32 scale, const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x2 = b.y + a.y * scale;
    f32 x3 = b.z + a.z * scale;
    x = b.x + a.x * scale;
    y = x2;
    z = x3;
}

f32 sead::Vector3f::normalize()
{
    f32 x2 = x;
    f32 y2 = y;
    f32 z2 = z;
    f32 length = __builtin_sqrtf(x2 * x2 + y2 * y2 + z2 * z2);
    if (!(length > 0.0f)) return length;
    f32 inverseLength = 1.0f / length;
    x = x2 * inverseLength;
    y = y2 * inverseLength;
    z = z2 * inverseLength;
    return length;
}

void crossProduct(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    f32 x2 = b->x;
    f32 y2 = b->y;
    f32 z2 = b->z;
    out->x = y * z2 - z * y2;
    out->y = z * x2 - x * z2;
    out->z = x * y2 - y * x2;
}

void al::syncRailTrans(al::LiveActor* actor)
{
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
}

bool al::moveRailTurn(al::LiveActor* actor, f32 speed, f32 edgeMargin)
{
    s32 isTurned = 0;
    if (speed < 0.0f) actor->mRailKeeper->mRailRider->reverse();
    f32 absSpeed = speed;
    al::RailRider* railRider = actor->mRailKeeper->mRailRider;
    if (!(absSpeed > 0.0f)) absSpeed = -absSpeed;
    railRider->mSpeed = absSpeed;
    railRider->move();
    actor->mRailKeeper->mRailRider->isReachedEdge();
    al::RailKeeper* railKeeper = actor->mRailKeeper;
    if (!(edgeMargin <= 0.0f)) {
        al::Rail* rail = railKeeper->mRail;
        if (rail->mIsClosed) goto L3F;
        al::RailRider* railRider2 = railKeeper->mRailRider;
        if (!railRider2->mIsGoingToEnd) {
            if (!(railRider2->mCoord < edgeMargin)) goto L3F;
        } else {
            f32 totalLength3 = rail->getTotalLength();
            if (!(totalLength3 - edgeMargin <= actor->mRailKeeper->mRailRider->mCoord)) goto L3F;
        }
    } else if (!railKeeper->mRailRider->isReachedEdge()) {
        goto L3F;
    }
    actor->mRailKeeper->mRailRider->reverse();
    isTurned = 1;
L3F:;
    if (speed < 0.0f) actor->mRailKeeper->mRailRider->reverse();
    return isTurned;
}

bool al::isActionEnd(al::LiveActor* actor)
{
    if (al::isExistSklAnim(actor)) return al::isSklAnimEnd(actor, 0);
    if (al::isExistMclAnim(actor)) return al::isMclAnimEnd(actor);
    if (al::isExistMtpAnim(actor)) return al::isMtpAnimEnd(actor);
    if (al::isExistMtsAnim(actor)) return al::isMtsAnimEnd(actor);
    if (al::isExistMatAnim(actor)) return al::isMatAnimEnd(actor, 0);
    if (!al::isExistVisAnim(actor)) return true;
    return al::isVisAnimEnd(actor);
}
