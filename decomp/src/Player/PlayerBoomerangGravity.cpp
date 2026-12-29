#include "Player/PlayerBoomerangGravity.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/Collider.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PlayerBoomerangNrvBrakeAbovePlayer.hpp"
#include "Library/Nerve/PlayerBoomerangNrvLoseSightAbovePlayer.hpp"
#include "Library/Nerve/PlayerBoomerangNrvReturnAbovePlayer.hpp"
#include "Library/Nerve/PlayerBoomerangNrvStopAbovePlayer.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBoomerang.hpp"
#include "Player/PlayerBoomerangParam.hpp"
#include "Types.hpp"

bool al::sendMsg23(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x23, sender, receiver);
}

bool al::sendMsgPlayerBoomerangBreak(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x17, sender, receiver);
}

bool al::isSensorHeightNear(al::LiveActor* actor, al::HitSensor* target, al::HitSensor* self, f32 margin)
{
    sead::Matrix34f invBaseMtx;
    sead::Vector3f localPos;
    invertMatrix(&invBaseMtx, actor->getBaseMtx());
    f32 x5 = target->mPosition.x;
    f32 y = target->mPosition.y;
    localPos.z = target->mPosition.z;
    localPos.x = x5;
    localPos.y = y;
    transformVector(&localPos, &invBaseMtx, &localPos);
    f32 heightDiff = localPos.y;
    if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
    return heightDiff < target->mRadius + margin ? 1 : 0;
}

void PlayerBoomerang::addGravityAbovePlayer()
{
    sead::Vector3f vector;
    sead::Vector3f fallVelocity;
    if (al::isNerve(this, &sPlayerBoomerangNrvBrakeAbovePlayer) || al::isNerve(this, &sPlayerBoomerangNrvStopAbovePlayer) || al::isNerve(this, &sPlayerBoomerangNrvReturnAbovePlayer) || al::isNerve(this, &sPlayerBoomerangNrvLoseSightAbovePlayer)) {
        sead::Vector3f* gravity = &al::getGravity(this);
        fallVelocity.setMul(*gravity, *mParam->mGravity);
        vector = fallVelocity;
        al::addVelocityLimit(this, vector, *mParam->mMaxFallSpeed);
    }
}

bool al::sendMsg21(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x15, sender, receiver);
}

al::HitSensor* al::tryGetCollidedGroundSensor(al::LiveActor* actor)
{
    al::Collider* collider = actor->mCollider;
    return collider->mFloorDepth >= 0.0f ? collider->mFloorHitInfo.mTriangle.mCollisionParts->mConnectedSensor : NULL;
}

al::HitSensor* al::tryGetCollidedWallSensor(al::LiveActor* actor)
{
    al::Collider* collider = actor->mCollider;
    return collider->mWallDepth >= 0.0f ? collider->mWallHitInfo.mTriangle.mCollisionParts->mConnectedSensor : NULL;
}
