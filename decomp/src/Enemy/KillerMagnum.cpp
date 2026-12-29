#include "Enemy/KillerMagnum.hpp"

#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KillerBase.hpp"
#include "Enemy/KillerGenerator.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Nerve/KillerBaseNrvExplosion.hpp"
#include "Library/Nerve/KillerBaseNrvFly.hpp"
#include "Library/Nerve/KillerMagnumNrvFall.hpp"
#include "Library/Nerve/KillerMagnumNrvHipDropDown.hpp"
#include "Library/Nerve/KillerMagnumNrvPrepare.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool KillerMagnum::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v6;
    KillerMagnumNrvHipDropDown* killerMagnumNrvHipDropDown;
    if (!mFlags.mIsDead && !al::isNerve(this, &sKillerMagnumNrvPrepare) && !al::isNerve(this, &sKillerMagnumNrvFall) && !al::isNerve(this, &sKillerMagnumNrvHipDropDown) && !al::isNerve(this, &sKillerBaseNrvExplosion)) {
        if (!al::isSensorName(self, "Body1")) {
            v6 = al::isSensorName(self, "Body2");
            if (!v6) return v6;
        }
        if (rp::isMsgPlayerHipDropAll(msg)) {
            killerMagnumNrvHipDropDown = &sKillerMagnumNrvHipDropDown;
        } else {
            killerMagnumNrvHipDropDown = (KillerMagnumNrvHipDropDown*)&sKillerMagnumNrvFall;
        }
        if (!rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, killerMagnumNrvHipDropDown)) {
            if (!al::isMsgPlayerBoomerangAttack(msg)) {
                if (!al::isMsgPlayerStatueTouch(msg)) {
                    if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerTailAttack(msg) || al::isMsgKickStoneAttack(msg)) {
                        rp::startHitReactionAttackerByMsg(msg, self, other);
                        return true;
                    }
                    if (!al::isMsgPlayerInvincibleAttack(msg)) {
                        v6 = al::isMsgKickKouraAttack(msg);
                        if (!v6) return v6;
                    }
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    if (al::isMsgPlayerInvincibleAttack(msg)) al::startHitReactionBlowHitDirect(this, other, self);
                    al::setNerve(this, &sKillerMagnumNrvFall);
                    return true;
                }
                s32 statueTouchTimer = mStatueTouchTimer;
                if (statueTouchTimer == 0) {
                    mStatueTouchTimer = 5;
                    return false;
                }
                if (statueTouchTimer >= 3) return false;
            }
            rp::appearCoinLimited(mGenerator, this, 3);
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::startHitReactionBlowHitDirect(this, other, self);
            al::setNerve(this, &sKillerBaseNrvExplosion);
            v6 = true;
            return v6;
        }
        return true;
    }
    return false;
}

void KillerMagnum::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!mFlags.mIsDead && !al::isNerve(this, &sKillerMagnumNrvPrepare) && !al::isNerve(this, &sKillerMagnumNrvFall) && !al::isNerve(this, &sKillerMagnumNrvHipDropDown) && !al::isNerve(this, &sKillerBaseNrvExplosion) && al::isSensorEnemyAttack(self)) {
        if (!al::isSensorPlayer(other)) {
            al::sendMsg41(other, self);
            al::sendMsg42(other, self);
        } else if (rp::sendMsgEnemyAttackCylinder(other, self, al::getTrans(this), mInitFront, 170.0f)) {
            al::setNerve(this, &sKillerBaseNrvExplosion);
            return;
        }
        if (al::isSensorEnemy(other) && !al::isSensorName(other, "Explode") && al::isHitCylinderSensor(other, al::getTrans(this), mInitFront, 170.0f)) al::sendMsgKillerAttack(other, self);
    }
}

bool KillerMagnum::appearFromGenerator()
{
    sead::Vector3f upDir;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    al::setNerve(this, &sKillerMagnumNrvPrepare);
    al::getTransPtr(this)->setMulAdd(-60.0f, mInitFront, mInitTrans);
    al::resetPosition(this);
    al::offCollide(this);
    vector.setMul(mInitFront, mSpeed);
    velocity = vector;
    al::setVelocity(this, velocity);
    sead::Vector3f* vector3f = &al::getGravity(this);
    f32 x23 = -vector3f->x;
    f32 x24 = -vector3f->y;
    upDir.z = -vector3f->z;
    upDir.x = x23;
    upDir.y = x24;
    al::makeQuatFrontUp(al::getQuatPtr(this), mInitFront, upDir);
    al::tryStartAction(this, "Appear");
    mMoveFrame = 0;
    appear();
    return true;
}

void KillerMagnum::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "KillerMagnum", NULL);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mInitTrans.x = vector3f->x;
    mInitTrans.y = vector3f->y;
    mInitTrans.z = vector3f->z;
    al::calcFrontDirByQuat(&mInitFront, this);
    al::initNerve(this, &sKillerMagnumNrvPrepare, 1);
    EnemyStatePressDown* statePressDown = new EnemyStatePressDown(this, &sKillerMagnumHipDropDownParam, "Wait");
    mStatePressDown = statePressDown;
    al::initNerveState(this, (al::NerveStateBase*)statePressDown, &sKillerMagnumNrvHipDropDown, "state:HipDropDown");
    al::onDrawClipping(this);
    al::offCollide(this);
    makeActorDead();
}

void KillerMagnum::control()
{
    if (al::isNerve(this, &sKillerBaseNrvFly)) {
        s32 moveFrame = mMoveFrame + 1;
        s32 lifeStep = mLifeStep;
        mMoveFrame = moveFrame;
        if (moveFrame == lifeStep) {
            al::setNerve(this, &sKillerBaseNrvExplosion);
            return;
        }
        s32 statueTouchTimer = mStatueTouchTimer;
        if (statueTouchTimer > 0) mStatueTouchTimer = statueTouchTimer - 1;
    }
}

void KillerMagnumNrvPrepare::execute(al::NerveKeeper* a1)
{
    ((KillerMagnum*)a1->mHost)->exePrepare();
}

KillerMagnum::KillerMagnum(const sead::SafeString& name)
    : KillerBase(name)
{
    mStatePressDown = NULL;
    mStatueTouchTimer = 0;
}

void KillerMagnumNrvFall::execute(al::NerveKeeper* a1)
{
    KillerMagnum* host = (KillerMagnum*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::addVelocityAgainstGravity(host, 20.0f);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmStompedS");
        al::onCollide(host);
    }
    al::isOnGround(host, 0);
    al::addVelocityToGravity(host, 3.5f);
    al::scaleVelocity(host, 0.98f);
    if (!al::isOnGround(host, 0)) {
        if (!al::isGreaterEqualStep(host, 0x14)) return;
    } else {
        al::startHitReactionOnGround(host);
    }
    al::startHitReactionDeath(host);
    host->mGenerator->tryAppearCountUpCoinThree(host);
    host->kill();
}

void KillerMagnumNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    KillerMagnum* host = (KillerMagnum*)a1->mHost;
    if (al::isFirstStep(host)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmStompedS");
    if (!al::updateNerveState(host)) return;
    host->mGenerator->tryAppearCountUpCoinThree(host);
    host->kill();
}
