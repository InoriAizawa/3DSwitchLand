#include "MapObj/MarioFlagParts.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/MarioFlagNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/MarioFlag.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MarioFlag::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "PoleGoal")) {
        if (al::isEqualString(objectName, "PoleGoalSuper") || al::isEqualString(objectName, "PoleGoalLast")) {
            mIsSuper = true;
            al::initActorWithArchiveName(this, info, "MarioFlagSuper", NULL);
        }
    } else {
        al::initActorWithArchiveName(this, info, "MarioFlag", NULL);
    }
    al::initNerve(this, &sMarioFlagNrvWait, 0);
    makeActorDead();
}

void MarioFlag::appearAtGoal(const sead::Vector3f& poleTrans, f32 grabHeight, f32 speedY)
{
    sead::Vector3f trans;
    f32 minHeight;
    f32 x2;
    f32 y;
    const char* animName;
    mPoleTrans.x = poleTrans.x;
    mPoleTrans.y = poleTrans.y;
    mPoleTrans.z = poleTrans.z;
    if (mIsSuper) {
        minHeight = 230.0f;
        x2 = 620.0f;
    } else {
        minHeight = 150.0f;
        x2 = 690.0f;
    }
    mMinHeight = minHeight;
    mMaxHeight = x2;
    y = poleTrans.y;
    f32 poleZ = poleTrans.z;
    trans.x = poleTrans.x;
    trans.y = y;
    trans.z = poleZ;
    trans.y = y + mMinHeight;
    al::setTrans(this, trans);
    f32 poleBottomY = poleTrans.y;
    s32 moveFrame = toInt((grabHeight - poleBottomY - 90.0f) / speedY);
    f32 moveHeight = grabHeight + 55.0f - poleBottomY - mMinHeight;
    if (moveFrame == 0) moveFrame = 1;
    if (moveHeight < 0.0f) {
        mVelocityY = 0.0f;
    } else {
        mVelocityY = moveHeight / (f32)moveFrame;
    }
    al::tryStartAction(this, "Appear");
    if (rp::isPlayerLuigi()) {
        animName = "Luigi";
    } else {
        animName = "Mario";
    }
    al::startMtpAnim(this, animName);
    makeActorAppeared();
}

MarioFlag::MarioFlag(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPoleTrans = *&sead::Vector3f::zero;
    mVelocityY = 0.0f;
    mIsSuper = false;
    mMinHeight = 0.0f;
    mMaxHeight = 0.0f;
    f32 zeroX = sead::Vector3f::zero.x;
    f32 zeroY = sead::Vector3f::zero.y;
    mEffectTrans.z = sead::Vector3f::zero.z;
    mEffectTrans.x = zeroX;
    mEffectTrans.y = zeroY;
}

void MarioFlagNrvWait::execute(al::NerveKeeper* a1)
{

}
