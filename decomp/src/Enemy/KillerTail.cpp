#include "Enemy/KillerTail.hpp"

#include "Boss/KoopaStateJumpSuper.hpp"
#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/KillerBase.hpp"
#include "Enemy/KillerGenerator.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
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
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/AddVelocityAgainstGravity.hpp"
#include "Library/Nerve/KillerTailNrvAppear.hpp"
#include "Library/Nerve/KillerTailNrvBlowDown.hpp"
#include "Library/Nerve/KillerTailNrvExplosion.hpp"
#include "Library/Nerve/KillerTailNrvFly.hpp"
#include "Library/Nerve/KillerTailNrvHipDropDown.hpp"
#include "Library/Nerve/KillerTailNrvPressDown.hpp"
#include "Library/Nerve/KillerTailNrvReflect.hpp"
#include "Library/Nerve/KillerTailNrvSpin.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool KillerTail::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f toPlayer;
    sead::Vector3f front;
    bool isReceived;
    KillerTailNrvHipDropDown* pressNerve;
    if (!mFlags.mIsDead) {
        if (!al::isSensorName(self, "AppearCheck")) {
            if (al::isNerve(this, &sKillerTailNrvAppear) || (al::isNerve(this, &sKillerTailNrvFly) && al::isLessStep(this, 4)) || al::isNerve(this, &sKillerTailNrvPressDown) || al::isNerve(this, &sKillerTailNrvBlowDown) || al::isNerve(this, &sKillerTailNrvHipDropDown) || al::isNerve(this, &sKillerTailNrvExplosion)) return false;
            isReceived = al::isSensorEnemyBody(self);
            if (!isReceived) return isReceived;
            if (!al::isMsgKillerAttack(msg)) {
                if (!al::isMsgPlayerFireBallAttack(msg)) {
                    if (!al::isMsgPlayerBoomerangAttack(msg)) {
                        if (!al::isMsgPlayerStatueTouch(msg)) {
                            if (!al::isMsgPlayerTailAttack(msg)) {
                                if (rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sKillerTailNrvBlowDown)) return true;
                                if (rp::isMsgPlayerHipDropAll(msg)) {
                                    pressNerve = &sKillerTailNrvHipDropDown;
                                } else {
                                    pressNerve = (KillerTailNrvHipDropDown*)&sKillerTailNrvPressDown;
                                }
                                bool isTrampled = rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, pressNerve);
                                if (isTrampled) return true;
                                return isTrampled;
                            }
                            if (al::isLessEqualStep(this, 0xA)) return false;
                            al::calcFrontDirByQuat(&front, this);
                            sead::Vector3f* vector3f = &rp::getPlayerPos();
                            f32 x45 = vector3f->x;
                            f32 y = vector3f->y;
                            toPlayer.z = vector3f->z;
                            toPlayer.x = x45;
                            toPlayer.y = y;
                            toPlayer.setSub(toPlayer, al::getTrans(this));
                            sead::Vector3f* vector3f2 = &al::getTrans(this);
                            f32 x50 = vector3f2->x;
                            f32 y2 = vector3f2->y;
                            mReflectDir.z = vector3f2->z;
                            mReflectDir.x = x50;
                            mReflectDir.y = y2;
                            mReflectDir.setSub(mReflectDir, al::getActorTrans(other));
                            mReflectDir.y = 0.0f;
                            al::normalizeOrZero(&mReflectDir);
                            rp::startHitReactionAttackerByMsg(msg, self, other);
                            al::startHitReaction(this, "\222\265\202\313\225\324\202\265" /* 跳ね返し */);
                            al::faceToDirection(this, mReflectDir);
                            al::setNerve(this, &sKillerTailNrvReflect);
                            mIsCollide = true;
                            return true;
                        }
                        s32 tailAttackTimer = mTailAttackTimer;
                        if (tailAttackTimer == 0) {
                            mTailAttackTimer = 5;
                            return false;
                        }
                        if (tailAttackTimer >= 3) return false;
                    }
                    rp::appearCoinLimited(mGenerator, this, 1);
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                    al::startHitReactionBlowHitDirect(this, other, self);
                    al::setNerve(this, &sKillerTailNrvExplosion);
                } else {
                    rp::startHitReactionAttackerByMsg(msg, self, other);
                }
                return true;
            }
            al::startHitReaction(this, "\203\107\203\154\203\176\201\133\203\161\203\142\203\147" /* エネミーヒット */, &other->mPosition);
        } else {
            isReceived = al::isMsgPlayerInvincibleAttack(msg);
            if (!isReceived) return isReceived;
        }
        al::setNerve(this, &sKillerTailNrvExplosion);
        isReceived = true;
        return isReceived;
    }
    return false;
}

void KillerTail::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f front;
    if (!mFlags.mIsDead) {
        if (al::isSensorName(self, "Explode") && al::isNerve(this, &sKillerTailNrvExplosion) && al::isLessEqualStep(this, 3) && al::isSensorEnemy(other)) {
            al::sendMsg53(other, self);
            return;
        }
        if (!al::isNerve(this, &sKillerTailNrvAppear) && (!al::isNerve(this, &sKillerTailNrvFly) || !al::isLessStep(this, 4)) && !al::isNerve(this, &sKillerTailNrvPressDown) && !al::isNerve(this, &sKillerTailNrvBlowDown) && !al::isNerve(this, &sKillerTailNrvHipDropDown) && !al::isNerve(this, &sKillerTailNrvExplosion) && !al::isNerve(this, &sKillerTailNrvReflect) && (!al::isSensorPlayer(other) || !al::isNerve(this, &sKillerTailNrvSpin) || !al::isSensorName(self, "Tail") || !al::sendMsgEnemyAttack(other, self)) && al::isSensorEnemyAttack(self)) {
            if (!al::isSensorName(self, "Tail")) {
                al::calcFrontDirByQuat(&front, al::getQuat(this));
                if (!al::isSensorPlayer(other)) {
                    if (!al::isSensorEnemy(other) || al::isSensorName(other, "Explode") || !mIsCollide || !al::isHitCylinderSensor(other, al::getTrans(this), front, 20.0f) || !al::sendMsgKillerAttack(other, self)) return;
                } else if (!rp::sendMsgEnemyAttackCylinder(other, self, al::getTrans(this), front, 20.0f)) {
                    return;
                }
                al::setNerve(this, &sKillerTailNrvExplosion);
                return;
            }
            al::sendMsg41(other, self);
        }
    }
}

bool KillerTail::appearFromGenerator()
{
    sead::Vector3f up;
    sead::Vector3f velocity;
    sead::Vector3f vector;
    al::setNerve(this, &sKillerTailNrvAppear);
    al::getTransPtr(this)->setMulAdd(-60.0f, mInitFront, mInitTrans);
    al::resetPosition(this);
    al::offCollide(this);
    vector.setMul(mInitFront, mSpeed);
    velocity = vector;
    al::setVelocity(this, velocity);
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x23 = -gravity->x;
    f32 x24 = -gravity->y;
    up.z = -gravity->z;
    up.x = x23;
    up.y = x24;
    al::makeQuatFrontUp(al::getQuatPtr(this), mInitFront, up);
    al::tryStartAction(this, "Appear");
    mFlyStep = 0;
    appear();
    return true;
}

void KillerTail::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "KillerTail", NULL);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    al::calcFrontDirByQuat(&mInitFront, this);
    al::initNerve(this, &sKillerTailNrvAppear, 2);
    al::setColliderFilterSpecialPurpose(this, "\210\332\223\256\220\247\214\300" /* 移動制限 */);
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, &sKillerTailBlowDownParam, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sKillerTailNrvBlowDown, "state:BlowDown");
    EnemyStatePressDown* hipDropDownState = new EnemyStatePressDown(this, &sKillerTailHipDropDownParam, "Wait");
    mHipDropDownState = hipDropDownState;
    al::initNerveState(this, (al::NerveStateBase*)hipDropDownState, &sKillerTailNrvHipDropDown, "state:HipDropDown");
    al::onDrawClipping(this);
    al::offCollide(this);
    makeActorDead();
}

void KillerTail::control()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f startOffset;
    sead::Vector3f front;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    al::CollisionPartsFilterBase filter;
    sead::Vector3f vector;
    if (al::isNerve(this, &sKillerTailNrvFly) || al::isNerve(this, &sKillerTailNrvReflect) || al::isNerve(this, &sKillerTailNrvSpin)) {
        mFlyStep++;
        al::calcFrontDirByQuat(&front, this);
        bool isHit = false;
        if (mIsCollide) {
            field<s32>(&filter, 0x0) = (s32)data_003D78B8;
            vector.setMul(front, mSpeed);
            arrow = vector;
            sead::Vector3f* trans = &al::getTrans(this);
            vector2.setMul(front, 70.0f);
            startOffset = vector2;
            vector3.setAdd(*trans, startOffset);
            arrowStart = vector3;
            isHit = al::getFirstPolyOnArrow(NULL, NULL, arrowStart, arrow, &filter, NULL);
        }
        if (mFlyStep != mLifeStep && !isHit) {
            s32 tailAttackTimer = mTailAttackTimer;
            if (tailAttackTimer > 0) mTailAttackTimer = tailAttackTimer - 1;
            return;
        }
        al::setNerve(this, &sKillerTailNrvExplosion);
    }
}

void KillerTailNrvPressDown::execute(al::NerveKeeper* a1)
{
    KillerTail* host = (KillerTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::addVelocityAgainstGravity(host, 20.0f);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmStompedS");
        al::onCollide(host);
        al::tryStartAction(host, "Wait");
    }
    al::isOnGround(host, 0);
    al::addVelocityToGravity(host, 3.5f);
    al::scaleVelocity(host, 0.98f);
    if (!al::isOnGround(host, 0)) {
        if (!al::isGreaterEqualStep(host, 0x14)) return;
        al::startHitReactionDeath(host);
        if (host->mGenerator->tryAppearSuperLeaf(host)) goto L4A;
    } else {
        al::startHitReactionOnGround(host);
        al::startHitReactionDeath(host);
        if (host->mGenerator->tryAppearSuperLeaf(host)) goto L4A;
    }
    host->mGenerator->tryAppearCountUpCoin(host);
L4A:;
    host->kill();
}

void KillerTailNrvAppear::execute(al::NerveKeeper* a1)
{
    KillerTail* host = (KillerTail*)a1->mHost;
    if (al::isFirstStep(host)) al::resetSeEmitterPosition(&((al::IUseAudioKeeper&)*host));
    if (al::isStep(host, host->mPrepareStep) && !al::isFirstStep(host)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmKillerPrepare");
    f32 appearValue = al::calcNerveValue(host, host->mPrepareStep, -60.0f, 0.0f);
    s32 prepareStep = host->mPrepareStep;
    f32 appearOffset = appearValue;
    f32 shakeRate = al::calcNerveRate(host, prepareStep, prepareStep + host->mShakeStep);
    f32 shakeOffset = sinF(shakeRate * 3.1415927f * 4.0f) * (1.0f - shakeRate) * 20.0f;
    al::getTransPtr(host)->setMulAdd(appearOffset + shakeOffset, host->mInitFront, host->mInitTrans);
    if (!al::isGreaterEqualStep(host, host->mPrepareStep + host->mShakeStep + host->mShotWaitStep)) return;
    if (!al::isFirstStep(host)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmKillerFire");
    al::setNerve(host, &sKillerTailNrvFly);
}

KillerTail::KillerTail(const sead::SafeString& name)
    : KillerBase(name)
{
    f32 x = sead::Vector3f::ez.x;
    f32 y = sead::Vector3f::ez.y;
    f32 z = sead::Vector3f::ez.z;
    mBlowDownState = NULL;
    mFlyStep = 0;
    mTailAttackTimer = 0;
    mReflectDir.x = x;
    mReflectDir.y = y;
    mReflectDir.z = z;
}

void KillerTailNrvFly::execute(al::NerveKeeper* a1)
{
    KillerTail* host = (KillerTail*)a1->mHost;
    if (al::isFirstStep(host)) al::startActionAtRandomFrame(host, "Wait");
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvKillerFlying", 2);
    if (!al::isGreaterEqualStep(host, 0x14)) {
        if (al::isCollided(host)) al::setNerve(host, &sKillerTailNrvExplosion);
    } else {
        al::setNerve(host, &sKillerTailNrvSpin);
    }
}

void KillerTailNrvSpin::execute(al::NerveKeeper* a1)
{
    KillerTail* host = (KillerTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Spin");
    al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeEmLvKillerFlying", 2);
    if (al::isActionEnd(host)) al::setNerve(host, &sKillerTailNrvFly);
}

void KillerTailNrvExplosion::execute(al::NerveKeeper* a1)
{
    KillerTail* host = (KillerTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Explosion");
        al::setVelocityZero(host);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeEmKillerExplode");
    }
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void KillerTailNrvReflect::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    sead::Vector3f vector;
    KillerTail* host = (KillerTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Reflect");
        al::setVelocityZero(host);
    }
    if (al::isActionEnd(host)) {
        vector.setMul(host->mReflectDir, host->mSpeed);
        velocity = vector;
        al::setVelocity(host, velocity);
        al::setNerve(host, &sKillerTailNrvFly);
    }
}

void KillerTailNrvBlowDown::execute(al::NerveKeeper* a1)
{
    KillerTail* host = (KillerTail*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    if (!host->mGenerator->tryAppearSuperLeaf(host)) host->mGenerator->tryAppearCoin(host, host->mBlowDownState);
    host->kill();
}

void KillerTailNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    KillerTail* host = (KillerTail*)a1->mHost;
    if (al::isFirstStep(host)) al::startHitReaction(host, "\203\161\203\142\203\166\203\150\203\215\203\142\203\166" /* ヒップドロップ */);
    if (!al::updateNerveState(host)) return;
    host->mGenerator->tryAppearCountUpCoin(host);
    host->kill();
}
