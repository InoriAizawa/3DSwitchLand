#include "Enemy/KabeheiParts.hpp"

#include "Enemy/BombHeiUpdateVelocity.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Kabehei.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KabeheiNrvAwake.hpp"
#include "Library/Nerve/KabeheiNrvBreak.hpp"
#include "Library/Nerve/KabeheiNrvJump.hpp"
#include "Library/Nerve/KabeheiNrvJumpStart.hpp"
#include "Library/Nerve/KabeheiNrvLandEnd.hpp"
#include "Library/Nerve/KabeheiNrvLandStart.hpp"
#include "Library/Nerve/KabeheiNrvSleep.hpp"
#include "Library/Nerve/KabeheiNrvSleepStart.hpp"
#include "Library/Nerve/KabeheiNrvWait.hpp"
#include "Library/Nerve/KabeheiNrvWalk.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool Kabehei::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f attackerOffset;
    if (!al::isNerve(this, &sKabeheiNrvBreak)) {
        if (!al::isMsgPlayerInvincibleTouch(msg)) {
            if (!al::isMsg8(msg)) {
                if (!al::isMsgPlayerInvincibleAttack(msg) && !al::isMsgPlayerStatueTouch(msg)) return false;
                attackerOffset = *&sead::Vector3f::zero;
                al::calcTransLocalOffset(&attackerOffset, this, other->mPosition);
                f32 offsetX = attackerOffset.x;
                if (!(offsetX > 0.0f)) offsetX = -offsetX;
                if (offsetX >= 100.0f) return false;
                f32 offsetY = attackerOffset.y;
                if (!(0.0f < offsetY) || offsetY >= 100.0f) return false;
                f32 offsetZ = attackerOffset.z;
                if (!(0.0f < offsetZ)) offsetZ = -offsetZ;
                if (offsetZ >= 75.0f) return false;
            }
        } else {
            rp::addPlayerInvincibleCombo(other, self);
        }
        rp::startHitReactionBlowHitByMsg(msg, this);
        al::LiveActor* breakModel = al::getSubActor(this, "\211\363\202\352\203\202\203\146\203\213" /* 壊れモデル */);
        breakModel->appear();
        al::invalidateCollisionParts(this);
        al::setNerve(this, &sKabeheiNrvBreak);
        return true;
    }
    return false;
}

void Kabehei::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f zero2;
    if (rp::isPlayerBodySensor(other) && (al::isNerve(this, &sKabeheiNrvWait) || al::isNerve(this, &sKabeheiNrvWalk) || al::isNerve(this, &sKabeheiNrvLandStart) || al::isNerve(this, &sKabeheiNrvLandEnd) || (al::isNerve(this, &sKabeheiNrvJump) && al::isGreaterStep(this, 0x18)))) {
        zero2 = *&sead::Vector3f::zero;
        al::calcTransLocalOffset(&zero2, this, other->mPosition);
        f32 offsetX = zero2.x;
        if (!(offsetX > 0.0f)) offsetX = -offsetX;
        if (offsetX < 100.0f) {
            f32 offsetY = zero2.y;
            if (0.0f < offsetY && offsetY < 100.0f) {
                f32 offsetZ = zero2.z;
                if (!(0.0f < offsetZ)) offsetZ = -offsetZ;
                if (offsetZ >= 75.0f || !al::sendMsgEnemyAttack(other, self)) {
                    f32 pushOffsetZ = zero2.z;
                    if (pushOffsetZ > -50.0f && pushOffsetZ < 75.0f) al::sendMsg42(other, self);
                }
            }
        }
    }
}

void Kabehei::init(const al::ActorInitInfo& info)
{
    s32 shadowType;
    const char* shadowName;
    al::initActor(this, info);
    al::initNerve(this, &sKabeheiNrvSleep, 0);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    al::initJointLocalTransController(this, &mEyeTrans, "Eye");
    al::calcSideDirByQuat(&mSideDir, this);
    al::tryGetArg0(&mMoveRange, info);
    shadowType = 0;
    al::tryGetArg7(&shadowType, info);
    s32 shadowKind = shadowType;
    if (shadowKind == 0) {
        shadowName = "ProgramShadow";
    } else {
        if (shadowKind != 1) goto L2F;
        shadowName = "ProgramShadowSmall";
    }
    if (shadowName) {
        al::initActorShadow(this, info, shadowName);
        al::setShadowLengthAll(this, 100.0f);
    }
L2F:;
    rp::initItemCountUpCoin(this, info, 3);
    makeActorAppeared();
}

void KabeheiNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f transWork;
    sead::Vector3f sideWork;
    sead::Vector3f jumpTransWork;
    sead::Vector3f heightOffset;
    sead::Vector3f sideOffset;
    sead::Vector3f jumpTrans;
    sead::Vector3f trans;
    sead::Vector3f heightWork;
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) host->mIsJumpLoop = false;
    if (al::isActionEnd(host)) {
        al::tryStartAction(host, "JumpLoop");
        host->mIsJumpLoop = true;
    }
    host->moveToPlayer(0.0f, 0.8f);
    host->updateEyeTrans();
    f32 jumpHeight = al::calcNerveUpDownValue(host, 0xE, 0xA, 0xE, 300.0f);
    heightWork.setMul(sead::Vector3f::ey, jumpHeight);
    heightOffset = heightWork;
    jumpTransWork.setAdd(host->mInitTrans, heightOffset);
    jumpTrans = jumpTransWork;
    sideWork.setMul(host->mSideDir, host->mMoveOffset);
    sideOffset = sideWork;
    transWork.setAdd(jumpTrans, sideOffset);
    trans = transWork;
    al::setTrans(host, trans);
    al::setShadowLengthAll(host, jumpHeight + 100.0f);
    if (al::isGreaterEqualStep(host, 0x26)) al::setNerve(host, &sKabeheiNrvLandStart);
}

void KabeheiNrvWalk::execute(al::NerveKeeper* a1)
{
    sead::Vector3f transWork;
    sead::Vector3f offset;
    sead::Vector3f trans;
    sead::Vector3f offsetWork;
    Kabehei* host = (Kabehei*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) {
        al::tryStartAction(host, host->mMoveDir == -1 ? "WalkLeft" : "WalkRight");
        host->mStopFrame = 0;
    }
    s32 moveDir = host->mMoveDir;
    s32 nextMoveDir = host->moveToPlayer(6.5f, 0.8f);
    host->mMoveDir = nextMoveDir;
    if (nextMoveDir == 0) host->mStopFrame++;
    if (nextMoveDir != moveDir) {
        if (nextMoveDir == -1) {
            al::tryStartAction(host, "WalkLeft");
        } else if (nextMoveDir == 0) {
            al::tryStartAction(host, "Wait");
        } else if (nextMoveDir == 1) {
            al::tryStartAction(host, "WalkRight");
        }
    }
    offsetWork.setMul(host->mSideDir, host->mMoveOffset);
    offset = offsetWork;
    transWork.setAdd(host->mInitTrans, offset);
    trans = transWork;
    al::setTrans(host, trans);
    bool isPlayerJump = rp::isPlayerJumpTrigger();
    if (!isPlayerJump) {
        bool isPlayerFront = host->updateEyeTrans();
        if (!isPlayerFront) {
            al::setNerve(host, &sKabeheiNrvSleepStart);
            return;
        }
        if (host->mStopFrame >= 5) al::setNerve(host, &sKabeheiNrvWait);
    } else {
        al::setNerve(host, &sKabeheiNrvJumpStart);
    }
}

void KabeheiNrvBreak::execute(al::NerveKeeper* a1)
{
    ((Kabehei*)a1->mHost)->exeBreak();
}

Kabehei::Kabehei(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mInitTrans.x = sead::Vector3f::zero.x;
    mInitTrans.y = y;
    mInitTrans.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mEyeTrans.x = sead::Vector3f::zero.x;
    mEyeTrans.y = y2;
    mEyeTrans.z = z2;
    mSideDir = *&sead::Vector3f::ex;
    mMoveRange = 0.0f;
    mMoveSpeed = 0.0f;
    mMoveOffset = 0.0f;
    mStopFrame = 0;
    mMoveDir = 0;
    mIsJumpLoop = false;
}

void KabeheiNrvLandStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f transWork;
    sead::Vector3f offset;
    sead::Vector3f trans;
    sead::Vector3f offsetWork;
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setShadowLengthAll(host, 100.0f);
        offsetWork.setMul(host->mSideDir, host->mMoveOffset);
        offset = offsetWork;
        transWork.setAdd(host->mInitTrans, offset);
        trans = transWork;
        al::setTrans(host, trans);
        al::tryStartAction(host, "LandStart");
    }
    host->mEyeTrans.setMul(host->mEyeTrans, 0.8f);
    if (!al::isGreaterStep(host, 0xA)) return;
    al::setNerve(host, &sKabeheiNrvLandEnd);
}

void KabeheiNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f transWork;
    sead::Vector3f offset;
    sead::Vector3f trans;
    sead::Vector3f offsetWork;
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        al::setShadowLengthAll(host, 100.0f);
    }
    host->mMoveDir = host->moveToPlayer(6.5f, 0.8f);
    offsetWork.setMul(host->mSideDir, host->mMoveOffset);
    offset = offsetWork;
    transWork.setAdd(host->mInitTrans, offset);
    trans = transWork;
    al::setTrans(host, trans);
    if (!rp::isPlayerJumpTrigger()) {
        if (!host->updateEyeTrans()) {
            al::setNerve(host, &sKabeheiNrvSleepStart);
            return;
        }
        if (host->mMoveDir != 0) al::setNerve(host, &sKabeheiNrvWalk);
    } else {
        al::setNerve(host, &sKabeheiNrvJumpStart);
    }
}

void KabeheiNrvAwake::execute(al::NerveKeeper* a1)
{
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Awake");
    host->updateEyeTrans();
    if (al::isActionEnd(host)) {
        al::setNerve(host, &sKabeheiNrvWait);
        return;
    }
    if (!rp::isPlayerJumpTrigger()) return;
    al::setNerve(host, &sKabeheiNrvJumpStart);
}

void KabeheiNrvSleep::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerOffset;
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "SleepLoop");
        al::invalidateDrawClipping(host);
    }
    host->mEyeTrans.setMul(host->mEyeTrans, 0.8f);
    if (!rp::isPlayerStatueOnGround()) {
        playerOffset = *&sead::Vector3f::zero;
        al::calcTransLocalOffset(&playerOffset, host, rp::getPlayerTrans());
        f32 playerOffsetZ = playerOffset.z;
        if (playerOffsetZ >= 0.0f && playerOffsetZ <= 800.0f) {
            al::setNerve(host, &sKabeheiNrvAwake);
            al::onDrawClipping(host);
        }
    }
}

void KabeheiNrvLandEnd::execute(al::NerveKeeper* a1)
{
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "LandEnd");
    host->mEyeTrans.setMul(host->mEyeTrans, 0.8f);
    if (al::isGreaterStep(host, 4) && rp::isPlayerJumpTrigger()) {
        al::setNerve(host, &sKabeheiNrvJumpStart);
        return;
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKabeheiNrvWait);
}

void KabeheiNrvJumpStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f transWork;
    sead::Vector3f offset;
    sead::Vector3f trans;
    sead::Vector3f offsetWork;
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "JumpStart");
    host->moveToPlayer(6.5f, 0.6f);
    offsetWork.setMul(host->mSideDir, host->mMoveOffset);
    offset = offsetWork;
    transWork.setAdd(host->mInitTrans, offset);
    trans = transWork;
    al::setTrans(host, trans);
    host->updateEyeTrans();
    if (al::isGreaterEqualStep(host, 4)) al::setNerve(host, &sKabeheiNrvJump);
}

void KabeheiNrvSleepStart::execute(al::NerveKeeper* a1)
{
    Kabehei* host = (Kabehei*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "SleepStart");
    host->mEyeTrans.setMul(host->mEyeTrans, 0.8f);
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKabeheiNrvSleep);
}
