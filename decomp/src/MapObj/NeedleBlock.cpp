#include "MapObj/NeedleBlock.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/NeedleBlockNrvMove.hpp"
#include "Library/Nerve/NeedleBlockNrvStop.hpp"
#include "Library/Nerve/NeedleBlockNrvWait.hpp"
#include "Library/Nerve/NeedleFloorNrvDelay.hpp"
#include "Library/Nerve/NeedleFloorNrvStop.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Rail/RailRiderIsReachedGoal.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NeedleFloor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool NeedleBlock::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v = al::isExistRail(this);
    if (v) {
        if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsg8(msg) && !al::isMsgPlayerStatueTouch(msg)) {
            if (!al::isMsgPlayerFireBallAttack(msg)) {
                v = al::isMsgPlayerBoomerangBreak(msg);
                if (!v) return v;
            }
            rp::startHitReactionAttackerByMsg(msg, self, other);
        } else {
            al::startHitReactionDeath(this);
            rp::appearPopCoin(this, al::getTrans(this), sead::Vector3f::ey, false);
            kill();
        }
        v = true;
    }
    return v;
}

void NeedleBlock::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) return;
    al::sendMsgEnemyAttack(other, self);
}

void NeedleBlock::initAfterPlacement()
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    if (mIsConnect) {
        vector5.x = 0.0f;
        vector5.y = 1.0f;
        vector5.z = 0.0f;
        al::calcUpDirByQuat(&vector5, this);
        vector.setMul(vector5, -200.0f);
        vector2 = vector;
        sead::Vector3f* vector3f = &al::getTrans(this);
        vector6.setMul(vector5, 50.0f);
        vector4 = vector6;
        vector7.setAdd(*vector3f, vector4);
        vector3 = vector7;
        al::attachMtxConnectorToCollision(mMtxConnector, this, vector3, vector2);
        sead::Vector3f* vector3f2 = &al::getTrans(this);
        f32 x19 = vector3f2->x;
        y = vector3f2->y;
        mInitTrans.z = vector3f2->z;
        mInitTrans.x = x19;
        mInitTrans.y = y;
        sead::Quatf* quatf = &al::getQuat(this);
        f32 w = quatf->w;
        f32 y2 = quatf->y;
        z = quatf->z;
        mInitQuat.x = quatf->x;
        mInitQuat.w = w;
        mInitQuat.y = y2;
        mInitQuat.z = z;
    }
    if (!al::isExistRail(this)) return;
    al::invalidateCollisionParts(this);
}

void NeedleBlock::init(const al::ActorInitInfo& info)
{
    const char* b10;
    al::tryGetObjectName(&b10, info);
    if (al::isEqualString(b10, "NeedleBlock") || al::isEqualString(b10, "NeedleBlockJoint")) al::initActorWithArchiveName(this, info, b10, NULL);
    al::tryGetArg0(&mRailSpeed, info);
    al::tryGetArg1(&mStopStep, info);
    if (!al::isExistRail(info)) {
        rp::initShadowByArg4AndArg5(this, info, &mClippingCenter);
        al::initNerve(this, &sNeedleBlockNrvWait, 0);
    } else {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
        rp::initShadowByArg4AndArg5(this, info, NULL);
        al::initNerve(this, &sNeedleBlockNrvMove, 0);
    }
    al::tryGetArg2(&mIsConnect, info);
    if (mIsConnect) {
        mMtxConnector = new al::MtxConnector();
    }
    rp::initItemPopCoin(this, info, 1);
    makeActorAppeared();
}

NeedleBlock::NeedleBlock(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mRailSpeed = 5.0f;
    mStopStep = 0x1E;
    mInitTrans = *&sead::Vector3f::zero;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = x5;
    mInitQuat.z = x6;
    mInitQuat.w = x7;
    mIsConnect = false;
    mMtxConnector = NULL;
    mClippingCenter.x = 0.0f;
    mClippingCenter.y = 0.0f;
    mClippingCenter.z = 0.0f;
}

void NeedleFloor::stopByStageSwitch()
{
    al::setNerve(this, &sNeedleFloorNrvStop);
}

void NeedleFloor::startByStageSwitch()
{
    if (!al::isNerve(this, &sNeedleFloorNrvStop)) return;
    al::setNerve(this, &sNeedleFloorNrvDelay);
}

void NeedleBlockNrvMove::execute(al::NerveKeeper* a1)
{
    NeedleBlock* host = (NeedleBlock*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Move");
    al::moveSyncRailTurn(host, host->mRailSpeed);
    if (!al::isRailReachedGoal(host)) return;
    al::setNerve(host, &sNeedleBlockNrvStop);
}

void NeedleBlockNrvWait::execute(al::NerveKeeper* a1)
{
    NeedleBlock* host = (NeedleBlock*)a1->mHost;
    if (!host->mIsConnect) return;
    al::setTrans(host, host->mInitTrans);
    al::setQuat(host, host->mInitQuat);
    al::connectPoseQT(host, host->mMtxConnector);
}

void NeedleBlockNrvStop::execute(al::NerveKeeper* a1)
{
    NeedleBlock* host = (NeedleBlock*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Wait");
    if (!al::isGreaterEqualStep(host, host->mStopStep)) return;
    al::setNerve(host, &sNeedleBlockNrvMove);
}
