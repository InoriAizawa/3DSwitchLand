#include "Item/ItemStateAppearTakeOutParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Item/ItemStateAppearTakeOut.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ItemStateAppearTakeOutNrvAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

void ItemStateAppearTakeOut::appear()
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f upVelocityInWater;
    sead::Vector3f frontVelocityInWater;
    sead::Vector3f velocityInWater;
    sead::Vector3f vector2;
    sead::Vector3f frontVelocity;
    sead::Vector3f upVelocity;
    sead::Vector3f frontDir;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    al::calcFrontDir(&frontDir, mActor);
    bool isInWater = al::isInWater(al::getTrans(mActor));
    mIsInWater = isInWater;
    if (!isInWater) {
        vector.setMul(frontDir, 8.0f);
        frontVelocity = vector;
        vector2.setMul(al::getGravity(mActor), -30.0f);
        f32 y = vector2.y;
        f32 z = vector2.z;
        upVelocity.x = vector2.x;
        upVelocity.y = y;
        upVelocity.z = z;
        vector3.setAdd(frontVelocity, upVelocity);
        velocity = vector3;
        al::setVelocity(mActor, velocity);
    } else {
        vector4.setMul(frontDir, 8.0f);
        frontVelocityInWater = vector4;
        vector5.setMul(al::getGravity(mActor), -30.0f);
        upVelocityInWater = vector5;
        vector6.setAdd(frontVelocityInWater, upVelocityInWater);
        velocityInWater = vector6;
        al::setVelocity(mActor, velocityInWater);
    }
    al::setNerve((al::LiveActor*)this, &sItemStateAppearTakeOutNrvAppear);
    al::tryStartAction(mActor, "TakeOut");
    al::invalidateClipping(mActor);
    al::invalidateHitSensors(mActor);
    al::onDrawClipping(mActor);
    al::onCollide(mActor);
    mIsDead = false;
}

void ItemStateAppearTakeOutNrvAppear::execute(al::NerveKeeper* a1)
{
    ((ItemStateAppearTakeOut*)a1->mHost)->exeAppear();
}

ItemStateAppearTakeOut::ItemStateAppearTakeOut(al::LiveActor* actor, ItemMoveParam* moveParam)
{
    mActor = actor;
    mMoveParam = moveParam;
    mRipplePos.x = 0.0f;
    mRipplePos.y = 0.0f;
    mRipplePos.z = 0.0f;
    mIsInWater = false;
    initNerve(&sItemStateAppearTakeOutNrvAppear, 0);
    al::IUseEffectKeeper* effectKeeper = (al::IUseEffectKeeper*)(void*)mActor;
    if (effectKeeper) effectKeeper = (al::IUseEffectKeeper*)((u8*)effectKeeper + 0x4);
    al::setEffectFollowPosPtr(effectKeeper, "Ripple", &mRipplePos);
}
