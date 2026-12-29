#include "Enemy/MagicBall.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GororiParts.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/MagicBallNrvDisappear.hpp"
#include "Library/Nerve/MagicBallNrvFly.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBoomerangGravity.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool MagicBall::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!mFlags.mIsDead && !al::isNerve(this, &sMagicBallNrvDisappear)) {
        if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) {
            isReceived = al::isMsgKickStoneAttack(msg);
            if (!isReceived) return isReceived;
        }
        rp::startHitReactionAttackerByMsg(msg, self, other);
        if (al::isMsgPlayerBoomerangAttack(msg)) al::sendMsgPlayerBoomerangBreak(other, self);
        al::setNerve(this, &sMagicBallNrvDisappear);
        return false;
    }
    isReceived = false;
    return isReceived;
}

void MagicBall::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (mFlags.mIsDead || al::isNerve(this, &sMagicBallNrvDisappear) || !al::isSensorPlayer(other)) return;
    al::sendMsgEnemyAttack(other, self);
    al::sendMsg44(other, self);
    al::setNerve(this, &sMagicBallNrvDisappear);
}

void MagicBall::shoot(const sead::Vector3f& trans, const sead::Vector3f& dir)
{
    sead::Vector3f upDir;
    al::resetPosition(this);
    al::setTrans(this, trans);
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 upZ = -gravity->z;
    f32 upY = -gravity->y;
    upDir.x = -gravity->x;
    upDir.y = upY;
    upDir.z = upZ;
    if (al::isParallelDirection(dir, upDir, 0.01f)) upDir = sead::Vector3f::ez;
    al::makeQuatFrontUp(al::getQuatPtr(this), dir, upDir);
    appear();
    al::setNerve(this, &sMagicBallNrvFly);
}

void MagicBall::init(const al::ActorInitInfo& info)
{
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "Kameck", "MagicBall");
    al::initNerve(this, &sMagicBallNrvFly, 0);
    al::onDrawClipping(this);
    makeActorDead();
}

MagicBall::MagicBall(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

void MagicBallNrvFly::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    sead::Vector3f velocityWork;
    sead::Vector3f frontDir;
    MagicBall* host = (MagicBall*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::emitEffect(&((al::IUseEffectKeeper&)*host), "MagicBall", NULL);
        al::calcFrontDirByQuat(&frontDir, host);
        velocityWork.setMul(frontDir, 12.0f);
        velocity = velocityWork;
        al::setVelocity(host, velocity);
    }
    if (!al::isGreaterStep(host, 0x78) && !al::isCollided(host)) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvMagicBallFly", 2);
        return;
    }
    al::setNerve(host, &sMagicBallNrvDisappear);
}

void MagicBallNrvDisappear::execute(al::NerveKeeper* a1)
{
    MagicBall* host = (MagicBall*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryDeleteEffect(&((al::IUseEffectKeeper&)*host), "MagicBall");
        al::emitEffect(&((al::IUseEffectKeeper&)*host), "Disappear", NULL);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmMagicBallVanish");
    }
    if (!al::isGreaterStep(host, 0x3C)) return;
    host->kill();
}
