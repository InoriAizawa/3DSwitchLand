#include "Enemy/Bubble.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GororiParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Wanwan.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatRotateX.hpp"
#include "Library/Nerve/BubbleNrvBlowDown.hpp"
#include "Library/Nerve/BubbleNrvDelay.hpp"
#include "Library/Nerve/BubbleNrvJump.hpp"
#include "Library/Nerve/BubbleNrvStandBy.hpp"
#include "Library/Nerve/BubbleNrvStop.hpp"
#include "Library/Nerve/BubbleNrvWaitUnderLava.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimator.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool Bubble::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (al::isNerve(this, &sBubbleNrvBlowDown)) {
        isReceived = false;
    } else {
        isReceived = al::isSensorName(self, "Body");
        if (isReceived) {
            isReceived = al::isMsgPlayerInvincibleAttack(msg);
            if (isReceived) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReactionBlowHitDirect(this, other, self);
                al::onCollide(this);
                mStateBlowDown->setBlowDirFromSensor(other);
                al::setNerve(this, &sBubbleNrvBlowDown);
                isReceived = true;
            }
        }
    }
    return isReceived;
}

void Bubble::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sBubbleNrvBlowDown) && al::isSensorName(self, "Attack")) {
        if (!al::isSensorPlayer(other)) {
            al::sendMsg50(other, self);
            return;
        }
        if (!al::sendMsg50(other, self)) al::sendMsg44(other, self);
    }
}

void Bubble::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::tryGetArg0(&mJumpHeight, info);
    al::tryGetArg1(&mGravity, info);
    al::tryGetArg2(&mWaitStep, info);
    al::tryGetArg3(&mDelayStep, info);
    al::moveTransLocalAxis(this, 1, -50.0f);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mInitTrans.x = vector3f->x;
    mInitTrans.y = vector3f->y;
    mInitTrans.z = vector3f->z;
    sead::Quatf* quatf = &al::getQuat(this);
    mInitQuat.x = quatf->x;
    mInitQuat.y = quatf->y;
    mInitQuat.z = quatf->z;
    mInitQuat.w = quatf->w;
    mStateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    rp::initItemCoin(this, info, 1);
    if (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        al::initNerve(this, &sBubbleNrvWaitUnderLava, 1);
    } else {
        al::initNerve(this, &sBubbleNrvStandBy, 1);
    }
    al::initNerveState(this, mStateBlowDown, &sBubbleNrvBlowDown, "state:BlowDown");
    al::offCollide(this);
    makeActorAppeared();
}

void BubbleNrvJump::execute(al::NerveKeeper* a1)
{
    Bubble* host = (Bubble*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateClipping(host);
        al::tryStartAction(host, "WaitUp");
        f32 jumpVelocity = __builtin_sqrtf(host->mGravity * host->mJumpHeight * 2.0f);
        al::setVelocityY(host, jumpVelocity);
        host->mJumpStep = toInt(jumpVelocity * 2.0f / host->mGravity);
    }
    s32 jumpStep = host->mJumpStep;
    if (al::isStep(host, (s32)((s32)(jumpStep + ((u32)jumpStep >> 0x1F)) >> 1) - 2)) al::tryStartAction(host, "Turn");
    if (al::isSklAnimEnd(host, 0)) {
        al::rotateQuatXDirDegree(host, 180.0f);
        al::tryStartAction(host, "WaitDown");
    }
    al::addVelocityToGravity(host, host->mGravity);
    if (al::isStep(host, host->mJumpStep - 2)) al::startHitReactionOnGround(host);
    if (!al::isGreaterEqualStep(host, host->mJumpStep - 1)) return;
    al::validateClipping(host);
    al::setNerve(host, &sBubbleNrvWaitUnderLava);
}

Bubble::Bubble(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mDelayStep = 0;
    mWaitStep = 0x1E;
    mJumpStep = 0;
    mJumpHeight = 500.0f;
    mGravity = 2.4f;
    mInitTrans = *&sead::Vector3f::zero;
    f32 x5 = sead::Quatf::unit.x;
    f32 s_00430504 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 courseMiniature = flt((s32)data_0043050C);
    mStateBlowDown = NULL;
    mInitQuat.x = x5;
    mInitQuat.y = s_00430504;
    mInitQuat.z = x6;
    mInitQuat.w = courseMiniature;
}

void BubbleNrvWaitUnderLava::execute(al::NerveKeeper* a1)
{
    Bubble* host = (Bubble*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::setTrans(host, host->mInitTrans);
        al::setQuat(host, host->mInitQuat);
        al::tryStartAction(host, "WaitUnderLava");
    }
    if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*host)) && al::isOnStageSwitchB(&((al::IUseStageSwitch&)*host))) {
        al::setNerve(host, &sBubbleNrvStop);
        return;
    }
    if (!al::isGreaterEqualStep(host, host->mWaitStep)) return;
    al::setNerve(host, &sBubbleNrvJump);
}

void BubbleNrvBlowDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f coinTrans;
    sead::Vector3f vector;
    Bubble* host = (Bubble*)a1->mHost;
    if (al::updateNerveState(host)) {
        al::startHitReactionDeath(host);
        vector.setAdd(al::getTrans(host), sBubbleCoinOffset);
        coinTrans = vector;
        rp::appearCountUpCoin(host, coinTrans);
        host->kill();
    }
}

void BubbleNrvDelay::execute(al::NerveKeeper* a1)
{
    Bubble* host = (Bubble*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mDelayStep)) return;
    al::setNerve(host, &sBubbleNrvWaitUnderLava);
}

void BubbleNrvStop::execute(al::NerveKeeper* a1)
{

}

void BubbleNrvStandBy::execute(al::NerveKeeper* a1)
{
    Bubble* host = (Bubble*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sBubbleNrvDelay);
}
