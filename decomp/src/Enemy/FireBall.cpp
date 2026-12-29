#include "Enemy/FireBall.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/FireBallTypes.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NrvFireBall__FireBallNrvShot.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 al::getMaxAbsElementIndex(const sead::Vector3f& vec)
{
    f32 x = vec.x;
    f32 y = vec.y;
    if (!(x > 0.0f)) x = -x;
    f32 z = vec.z;
    if (!(y > 0.0f)) y = -y;
    f32 absX = x;
    f32 absY = y;
    if (!(z > 0.0f)) z = -z;
    return absX > absY && x > z ? 0 : (y > z ? 1 : 2);
}

void al::makeMtxFrontNoSupport(sead::Matrix34f* mtx, const sead::Vector3f& front)
{
    sead::Vector3f up;
    if (al::getMaxAbsElementIndex(front) == 1) {
        up = sead::Vector3f::ez;
    } else {
        up.x = sead::Vector3f::ey.x;
        up.y = flt((s32)data_004305D8);
        up.z = data_004305DC;
    }
    al::makeMtxFrontUp(mtx, front, up);
}

sead::Quatf* al::makeQuatFrontNoSupport(sead::Quatf* quat, const sead::Vector3f& front)
{
    sead::Matrix34f mtx;
    sead::Matrix34f identityMtx;
    nn::math::MTX34Copy(&identityMtx, &sIdentityMatrix34);
    al::makeMtxFrontNoSupport(&mtx, front);
    makeQuat(quat, &mtx);
    return quat;
}

bool FireBall::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isBroken;
    if (!al::isMsg9(msg) && !al::isMsgPlayerStatueTouch(msg) && !al::isMsgKickStoneAttack(msg)) {
        isBroken = al::isMsgPlayerInvincibleAttack(msg);
        if (!isBroken) return isBroken;
    }
    kill();
    if (al::isMsgPlayerInvincibleAttack(msg)) {
        isBroken = false;
    } else {
        isBroken = true;
    }
    return isBroken;
}

void FireBall::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if ((!al::isSensorPlayer(other) || !al::sendMsgEnemyAttack(other, self)) && (((!al::isSensorEnemy(other) || !al::isGreaterEqualStep(this, 0xA)) && !al::isSensorMapObj(other)) || !al::sendMsg50(other, self))) return;
    kill();
}

void FireBall::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "FireBall", NULL);
    al::initNerve(this, &sFireBallNrvShot, 0);
    makeActorDead();
}

void FireBall::shoot(const sead::Vector3f& trans, const sead::Vector3f& dir, f32 speed)
{
    sead::Vector3f shootDir;
    sead::Vector3f velocity;
    sead::Vector3f scaledDir;
    al::setTrans(this, trans);
    al::tryNormalize(&shootDir, dir);
    al::makeQuatFrontNoSupport(al::getQuatPtr(this), shootDir);
    scaledDir.setMul(shootDir, speed);
    velocity = scaledDir;
    al::setVelocity(this, velocity);
    al::setNerve(this, &sFireBallNrvShot);
    al::invalidateClipping(this);
    makeActorAppeared();
}

FireBall::FireBall(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

void NrvFireBall::FireBallNrvShot::execute(al::NerveKeeper* a1)
{
    FireBall* host = (FireBall*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartActionIfExist(host, "Shot");
    if (al::isCollided(host)) {
        al::startHitReactionBreak(host);
        host->kill();
        return;
    }
    if (!al::isGreaterStep(host, 0x5A)) return;
    al::startHitReactionDeath(host);
    host->kill();
}
