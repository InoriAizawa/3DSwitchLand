#include "Enemy/Nokonoko.hpp"

#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/KickKoura.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NokonokoNrvBlowDown.hpp"
#include "Library/Nerve/NokonokoNrvKill.hpp"
#include "Library/Nerve/NokonokoNrvTailAttack.hpp"
#include "Library/Nerve/NokonokoNrvTrample.hpp"
#include "Library/Nerve/NokonokoNrvWalk.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool Nokonoko::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isNerve(this, &sNokonokoNrvBlowDown) && !al::isNerve(this, &sNokonokoNrvTrample) && !al::isNerve(this, &sNokonokoNrvKill)) {
        if (!al::isNerve(this, &sNokonokoNrvTailAttack) && !al::isNerve(this, &sNokonokoNrvTrample)) {
            if (rp::isMsgPlayerTrample(msg, other, self) || rp::isMsgPlayerHipDropAll(msg)) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(this, "\223\245\202\335" /* 踏み */);
                al::setNerve(this, &sNokonokoNrvTrample);
                return true;
            }
            if (al::isMsgPlayerTailAttack(msg)) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(this, "\202\265\202\301\202\333" /* しっぽ */);
                al::setNerve(this, &sNokonokoNrvTailAttack);
                return true;
            }
            if (al::isMsgPlayerFireBallAttack(msg)) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(this, "\203\164\203\100\203\103\203\101" /* ファイア */);
                al::setNerve(this, &sNokonokoNrvTailAttack);
                return true;
            }
            if (al::isMsgPlayerBoomerangAttack(msg)) {
                rp::startHitReactionAttackerByMsg(msg, self, other);
                al::startHitReaction(this, "\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
                al::setNerve(this, &sNokonokoNrvTrample);
                return true;
            }
            if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgKickKouraAttack(msg)) {
                isReceived = al::isMsgKickStoneAttack(msg);
                if (!isReceived) return isReceived;
            }
            rp::startBlowDownByMsg(msg, other, self, mStateBlowDown);
            al::setNerve(this, &sNokonokoNrvBlowDown);
        } else {
            if (!al::isMsgPlayerKick(msg)) {
                isReceived = al::isMsgPlayerTailAttack(msg);
                if (!isReceived) return isReceived;
            }
            if (al::isLessEqualStep(this, 8)) goto L2D;
            sead::Quatf* quat = &al::getQuat(this);
            sead::Vector3f* trans = &al::getTrans(this);
            mKickKoura->appearRotate(*trans, *quat, 0.0f);
            kill();
        }
        return true;
    }
L2D:;
    isReceived = false;
    return isReceived;
}

void Nokonoko::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isSensorPlayer(other)) {
        if (al::isSensorEnemy(other)) al::sendMsg41(other, self);
    } else if (al::getHitSensor(this, "Attack") == self) {
        al::sendMsg41(other, self);
        if (!al::isNerve(this, &sNokonokoNrvBlowDown) && !al::isNerve(this, &sNokonokoNrvTrample) && !al::isNerve(this, &sNokonokoNrvTailAttack) && !al::isNerve(this, &sNokonokoNrvKill)) rp::sendMsgEnemyAttackUnlessTrampled(other, self);
    }
}

void Nokonoko::init(const al::ActorInitInfo& info)
{
    sead::Vector2f rangeX;
    sead::Vector2f rangeY;
    sead::Vector3f lookAxis;
    al::initActorWithArchiveName(this, info, "Nokonoko", NULL);
    if (!al::isExistRail(this)) {
        al::calcFrontDir(&mFrontDir, this);
    } else {
        al::setSyncRailToNearestPos(this);
        al::initRailClippingInfo(&mClippingTrans, this, 100.0f, 100.0f);
        al::offCollide(this);
    }
    KickKoura* kickKoura_ = new KickKoura("\203\155\203\122\203\155\203\122\227\160\203\114\203\142\203\116\215\142\227\205" /* ノコノコ用キック甲羅 */);
    mKickKoura = kickKoura_;
    vcall<void>(kickKoura_, 0x4, (s32)&info);
    KickKoura* kickKoura2_ = mKickKoura;
    kickKoura2_->makeActorDead();
    mLookAtController = al::initJointLookAtController(this, 1);
    f32 axisY = -flt((s32)data_004305D8);
    f32 axisZ = -data_004305DC;
    lookAxis.x = -sead::Vector3f::ey.x;
    lookAxis.y = axisY;
    lookAxis.z = axisZ;
    rangeY.x = -30.0f;
    rangeY.y = 30.0f;
    rangeX.x = -30.0f;
    rangeX.y = 30.0f;
    al::appendJointLookAt(mLookAtController, this, "Head", &rangeX, 0.07f, &rangeY, &lookAxis, &sead::Vector3f::ex);
    rp::initItemCoin(this, info, 1);
    al::initNerve(this, &sNokonokoNrvWalk, 1);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sNokonokoNrvBlowDown, "state:Blow");
    al::trySyncStageSwitchAppear(this);
}

void NokonokoNrvTrample::execute(al::NerveKeeper* a1)
{
    ((Nokonoko*)a1->mHost)->exeTrample();
}

void Nokonoko::exeTrample()
{
    sead::Vector3f tailJump;
    sead::Vector3f trampleJump;
    if (al::isFirstStep(this)) {
        if (!al::isNerve(this, &sNokonokoNrvTailAttack)) {
            al::tryStartAction(this, "Trample");
            sead::Vector3f* trampleVelocity = al::getVelocityPtr(this);
            trampleJump.setMul(sead::Vector3f::ey, 30.0f);
            *trampleVelocity = trampleJump;
        } else {
            al::tryStartAction(this, "TailAttack");
            sead::Vector3f* tailVelocity = al::getVelocityPtr(this);
            tailJump.setMul(sead::Vector3f::ey, 40.0f);
            *tailVelocity = tailJump;
        }
        mRotateSpeed = 20.0f;
        al::onCollide(this);
    }
    al::addVelocityToGravity(this, 4.0f);
    al::scaleVelocity(this, 0.995f);
    al::rotateQuatYDirDegree(this, mRotateSpeed);
    if (!al::isOnGround(this, 0) && !al::isActionEnd(this)) return;
    sead::Quatf* quat = &al::getQuat(this);
    sead::Vector3f* trans = &al::getTrans(this);
    mKickKoura->appearRotate(*trans, *quat, mRotateSpeed);
    al::setNerve(this, &sNokonokoNrvKill);
}

void Nokonoko::control()
{
    sead::Vector3f lookAtPos;
    if (al::isNerve(this, &sNokonokoNrvBlowDown) || al::isNerve(this, &sNokonokoNrvTrample) || al::isNerve(this, &sNokonokoNrvTailAttack) || al::isNerve(this, &sNokonokoNrvKill)) {
        mLookAtController->mIsValid = false;
        return;
    }
    lookAtPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    mLookAtController->setTargetPos(lookAtPos);
}

void NokonokoNrvWalk::execute(al::NerveKeeper* a1)
{
    ((Nokonoko*)a1->mHost)->exeWalk();
}

Nokonoko::Nokonoko(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlowDown = NULL;
    mKickKoura = NULL;
    mRotateSpeed = 0.0f;
    mClippingTrans = *&sead::Vector3f::zero;
    f32 frontX = sead::Vector3f::ez.x;
    f32 frontY = sead::Vector3f::ez.y;
    f32 frontZ = sead::Vector3f::ez.z;
    mLookAtController = NULL;
    mFrontDir.x = frontX;
    mFrontDir.y = frontY;
    mFrontDir.z = frontZ;
}

void NokonokoNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Nokonoko* host = (Nokonoko*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void NokonokoNrvTailAttack::execute(al::NerveKeeper* a1)
{
    ((Nokonoko*)a1->mHost)->exeTrample();
}

void NokonokoNrvKill::execute(al::NerveKeeper* a1)
{
    Nokonoko* host = (Nokonoko*)a1->mHost;
    host->kill();
}
