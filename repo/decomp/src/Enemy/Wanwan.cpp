#include "Enemy/Wanwan.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BombHeiUpdateVelocity.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/WanwanRoot.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/QuatRotateX.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WanwanNrvAttack.hpp"
#include "Library/Nerve/WanwanNrvAttackEnd.hpp"
#include "Library/Nerve/WanwanNrvAttackSign.hpp"
#include "Library/Nerve/WanwanNrvAttackSuccess.hpp"
#include "Library/Nerve/WanwanNrvBlowDown.hpp"
#include "Library/Nerve/WanwanNrvHitReaction.hpp"
#include "Library/Nerve/WanwanNrvReturn.hpp"
#include "Library/Nerve/WanwanNrvWait.hpp"
#include "Library/Nerve/WanwanRootNrvPressDown.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/Chain.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyStateBlowDown::faceToAttacker(const sead::Vector3f& attackerTrans)
{
    sead::Vector3f frontDir;
    al::faceToTarget(mActor, attackerTrans);
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, mActor);
    f32 x9 = -frontDir.y;
    f32 x10 = -frontDir.z;
    mBlowDir.x = -frontDir.x;
    mBlowDir.y = x9;
    mBlowDir.z = x10;
}

void al::calcSideDirToTarget(sead::Vector3f* sideDir, al::LiveActor* actor, const sead::Vector3f& targetTrans)
{
    sead::Vector3f side;
    sead::Vector3f targetDir;
    sead::Vector3f diff;
    diff.setSub(targetTrans, al::getTrans(actor));
    targetDir = diff;
    crossProduct(&side, &al::getGravity(actor), &targetDir);
    al::tryNormalize(sideDir, side);
}

void al::calcVelocityBlowAttack(sead::Vector3f* velocity, al::LiveActor* actor, const sead::Vector3f& attackerTrans, f32 speedH, f32 speedV)
{
    sead::Vector3f blowDir;
    sead::Vector3f diff;
    diff.setSub(al::getTrans(actor), attackerTrans);
    blowDir = diff;
    al::normalizeOrZero(&blowDir);
    al::calcVelocityBlowDir(velocity, actor, blowDir, speedH, speedV);
}

void al::startHitReactionBlowHit(al::LiveActor* actor, al::HitSensor* sensor, al::HitSensor* otherSensor)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) {
        al::ActorHitReactionCtrl* hitReactionCtrl = actorActionKeeper->mHitReactionCtrl;
        if (hitReactionCtrl) hitReactionCtrl->startReaction("\220\201\202\253\224\362\202\321\203\161\203\142\203\147" /* 吹き飛びヒット */, NULL, sensor, otherSensor);
    }
}

void al::rotateQuatXDirDegree(al::LiveActor* actor, f32 degree)
{
    sead::Quatf* quatf = al::getQuatPtr(actor);
    al::rotateQuatXDirDegree(quatf, *quatf, degree);
}

bool Wanwan::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f sideVelocityPlus;
    sead::Vector3f sideDir;
    sead::Vector3f sideVelocityMinus;
    if ((al::isMsgPlayerTailAttack(msg) || al::isMsgKickStoneAttack(msg) || al::isMsgKickKouraReflect(msg) || al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg) || al::isMsgPlayerStatueTouch(msg)) && !al::isNerve(this, &sWanwanNrvBlowDown) && (!al::isNerve(this, &sWanwanNrvHitReaction) || al::isGreaterStep(this, 5))) {
        al::calcVelocityBlowAttack(&mMoveVelocity, this, al::getActorTrans(other), 12.0f, 30.0f);
        al::onDrawClipping(this);
        if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg)) {
            al::startHitReaction(this, "\215\125\214\202\224\275\211\236" /* 攻撃反応 */);
        } else {
            al::startHitReactionHit(this);
        }
        rp::startHitReactionAttackerByMsg(msg, self, other);
        al::setNerve(this, &sWanwanNrvHitReaction);
        return true;
    }
    if ((al::isMsgPlayerInvincibleAttack(msg) || al::isMsg9(msg)) && !al::isNerve(this, &sWanwanNrvBlowDown)) {
        al::onCollide(this);
        al::startHitReactionBlowHit(this, other, self);
        sead::Vector3f* attackerTrans = &al::getActorTrans(other);
        mBlowDownState->faceToAttacker(*attackerTrans);
        s32 actorNum = mChainGroup->mActorNum;
        for (s32 i = 0; actorNum > i; i++) {
            al::LiveActor* chain = mChainGroup->mActors[i];
            sead::Vector3f* velocity = &al::getVelocity(this);
            al::turnRandomVector(al::getVelocityPtr(chain), *velocity, 20.0f);
        }
        al::setNerve(this, &sWanwanNrvBlowDown);
        return true;
    }
    if (al::isMsg10(msg) || (!al::isMsgPlayerTrample(msg) && !rp::isMsgTrample7Or10(msg)) || al::isNerve(this, &sWanwanNrvBlowDown) || (al::isNerve(this, &sWanwanNrvHitReaction) && !al::isGreaterStep(this, 5))) return false;
    al::calcVelocityBlowAttack(&mMoveVelocity, this, al::getActorTrans(other), 25.0f, 0.0f);
    al::calcSideDirToTarget(&sideDir, this, mRootTrans);
    if (!al::isNearZero(sideDir, 0.001f)) {
        if (!(mMoveVelocity.x * sideDir.x + mMoveVelocity.y * sideDir.y + mMoveVelocity.z * sideDir.z > 0.0f)) {
            sideVelocityMinus.setMul(sideDir, -25.0f);
            mMoveVelocity = sideVelocityMinus;
        } else {
            sideVelocityPlus.setMul(sideDir, 25.0f);
            mMoveVelocity = sideVelocityPlus;
        }
    }
    al::onDrawClipping(this);
    rp::startHitReactionAttackerByMsg(msg, self, other);
    al::startHitReaction(this, "\223\245\202\334\202\352" /* 踏まれ */);
    al::setNerve(this, &sWanwanNrvHitReaction);
    return true;
}

void WanwanNrvBlowDown::execute(al::NerveKeeper* a1)
{
    sead::Vector3f breakVelocity;
    Wanwan* host = (Wanwan*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 actorNum = host->mChainGroup->mActorNum;
        for (s32 i = 0; i < actorNum; i++) {
            al::LiveActor* chain = host->mChainGroup->mActors[i];
            f32 angle = (al::getRandom(-20.0f, 20.0f) + (f32)i * 72.0f) * 0.017453292f;
            f32 velocityX = cosF(angle) * 5.0f;
            f32 velocityZ = sinF(angle) * -5.0f;
            breakVelocity.x = velocityX;
            breakVelocity.y = 45.0f;
            breakVelocity.z = velocityZ;
            ((Chain*)chain)->startBreak(breakVelocity);
        }
    }
    if (!al::updateNerveState(host)) return;
    if (!host->mRoot->mFlags.mIsDead) {
        WanwanRoot* root = host->mRoot;
        root->kill();
        al::startHitReactionBreak(host->mRoot);
    }
    rp::appearCountUpCoinThreeThunk(host, al::getTrans(host));
    host->kill();
}

void Wanwan::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sWanwanNrvBlowDown) || !al::isSensorEnemyAttack(self) || al::isNerve(this, &sWanwanNrvBlowDown) || (al::isNerve(this, &sWanwanNrvHitReaction) && !al::isGreaterStep(this, 5)) || !al::sendMsgEnemyAttack(other, self) || (!al::isNerve(this, &sWanwanNrvWait) && !al::isNerve(this, &sWanwanNrvReturn) && !al::isNerve(this, &sWanwanNrvHitReaction) && !al::isNerve(this, &sWanwanNrvAttackEnd))) return;
    al::setNerve(this, &sWanwanNrvAttackSuccess);
}

void WanwanNrvAttackSign::execute(al::NerveKeeper* a1)
{
    sead::Vector3f attackOffsetCopy;
    sead::Vector3f attackEndTrans;
    sead::Vector3f playerDir;
    sead::Vector3f playerTrans;
    sead::Vector3f rootToPlayer;
    sead::Vector3f attackDir;
    sead::Vector3f attackOffset;
    sead::Vector3f signTrans;
    f32 y;
    f32 z;
    Wanwan* host = (Wanwan*)a1->mHost;
    bool v = al::isFirstStep(host);
    if (v) {
        al::tryStartAction(host, "AttackSign");
        sead::Vector3f* trans = &al::getTrans(host);
        host->mAttackStartTrans.x = trans->x;
        host->mAttackStartTrans.y = trans->y;
        host->mAttackStartTrans.z = trans->z;
    }
    bool v5 = al::isLessStep(host, 0x19);
    if (v5) {
        sead::Vector3f* vector3f2 = &rp::getPlayerPos();
        f32 x13 = vector3f2->x;
        y = vector3f2->y;
        playerTrans.z = vector3f2->z;
        playerTrans.x = x13;
        playerTrans.y = y;
        rootToPlayer.setSub(playerTrans, host->mRootTrans);
        f32 x18 = rootToPlayer.x;
        f32 y2 = rootToPlayer.y;
        z = rootToPlayer.z;
        playerDir.x = x18;
        playerDir.y = y2;
        playerDir.z = z;
        f32 playerDistance = __builtin_sqrtf(x18 * x18 + y2 * y2 + z * z);
        if (playerDistance > 1.0f) {
            f32 dirY = 0.0f;
            attackDir.x = playerDir.x;
            attackDir.y = y2;
            attackDir.z = z;
            attackDir.y = dirY;
            bool v7 = al::normalizeOrZero(&attackDir);
            if (v7) attackDir = host->mFrontDir;
            playerDir.setDiv(playerDir, playerDistance);
            f32 y3 = playerDir.y;
            f32 x28 = y3 <= 0.995f ? y3 : 0.995f;
            if (x28 > dirY) dirY = x28;
            attackDir.y = dirY;
            al::normalizeOrZero(&attackDir);
            attackOffset.setMul(attackDir, playerDistance);
            attackOffsetCopy = attackOffset;
            attackEndTrans.setAdd(host->mRootTrans, attackOffsetCopy);
            f32 x40 = attackEndTrans.z;
            f32 x41 = attackEndTrans.y;
            host->mAttackEndTrans.x = attackEndTrans.x;
            host->mAttackEndTrans.y = x41;
            host->mAttackEndTrans.z = x40;
            host->mPitchDegree = -(asinF(attackDir.y) * 57.295776f);
        }
    }
    f32 y4 = host->mRootTrans.y;
    f32 z2 = host->mRootTrans.z;
    signTrans.x = host->mRootTrans.x;
    signTrans.y = y4;
    signTrans.z = z2;
    signTrans.y = y4 + 65.0f;
    f32 rate = al::calcNerveSmoothRate(host, 8);
    al::lerpVec(al::getTransPtr(host), host->mAttackStartTrans, signTrans, rate);
    f32* transY = &al::getTransPtr(host)->y;
    f32 jumpHeight = al::calcNerveUpDownValue(host, 4, 0, 4, 40.0f);
    *transY = jumpHeight + *transY;
    bool v15 = al::isStep(host, 8);
    if (v15) al::startHitReaction(host, "\215\125\214\202\227\134\222\233\222\206\222\205\222\156" /* 攻撃予兆中着地 */);
    al::turnVecToTarget(host, &host->mFrontDir, host->mAttackEndTrans, 20.0f);
    host->updateChain(false);
    bool v23 = al::isGreaterStep(host, 0x1E);
    if (v23) {
        al::onDrawClipping(host);
        al::setNerve(host, &sWanwanNrvAttack);
    }
}

void WanwanNrvHitReaction::execute(al::NerveKeeper* a1)
{
    ((Wanwan*)a1->mHost)->exeHitReaction();
}

void Wanwan::init(const al::ActorInitInfo& info)
{
    al::initSubActorKeeper(this, info, NULL, 5);
    al::initActorWithArchiveName(this, info, "Wanwan", NULL);
    sead::Vector3f* trans = &al::getTrans(this);
    mRootTrans.x = trans->x;
    mRootTrans.y = trans->y;
    mRootTrans.z = trans->z;
    al::calcFrontDir(&mFrontDir, this);
    al::calcTransLocalOffsetY(al::getTransPtr(this), this, 65.0f);
    al::setClippingInfo(this, &mRootTrans, 500.0f);
    void* p = operator new(0x14);
    if (p) {
        new (p) al::LiveActorGroup("\215\275\203\212\203\130\203\147" /* 鎖リスト */, 5);
        field<s32>(p, 0x0) = (s32)data_003D664C;
    }
    mChainGroup = (al::LiveActorGroup*)p;
    for (s32 i = 0; 5 > i; i++) {
        void* chainActor = operator new(0x6C);
        void* p4 = chainActor;
        if (p4) {
            new (p4) Chain("\215\275" /* 鎖 */, "WanwanChain", NULL);
            chainActor = p4;
        }
        al::initCreateActorNoPlacementInfo((al::LiveActor*)chainActor, info);
        al::setTrans((al::LiveActor*)chainActor, mRootTrans);
        al::LiveActorGroup* chainGroup = mChainGroup;
        chainGroup->registerActor((al::LiveActor*)chainActor);
        al::registerSubActorSyncClipping(this, (al::LiveActor*)chainActor);
    }
    WanwanRoot* root = new WanwanRoot("\215\275\215\252\226\173" /* 鎖根本 */);
    mRoot = root;
    al::initCreateActorWithPlacementInfo((al::LiveActor*)root, info);
    rp::initItemCountUpCoin(this, info, 3);
    al::offCollide(this);
    al::initNerve(this, &sWanwanNrvWait, 1);
    EnemyStateBlowDown* blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    mBlowDownState = blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sWanwanNrvBlowDown, "state:BlowDown");
    makeActorAppeared();
}

void Wanwan::control()
{
    if (!al::isNerve(this, &sWanwanNrvBlowDown)) {
        if (mRoot->isPressDown()) {
            al::onCollide(this);
            sead::Vector3f* rootTrans = &al::getTrans(mRoot);
            mBlowDownState->faceToAttacker(*rootTrans);
            s32 actorNum = mChainGroup->mActorNum;
            for (s32 i = 0; actorNum > i; i++) {
                al::LiveActor* chain = mChainGroup->mActors[i];
                sead::Vector3f* velocity = &al::getVelocity(this);
                al::turnRandomVector(al::getVelocityPtr(chain), *velocity, 20.0f);
            }
            al::setNerve(this, &sWanwanNrvBlowDown);
            return;
        }
        if (!al::isNerve(this, &sWanwanNrvAttackSign) && !al::isNerve(this, &sWanwanNrvAttack) && !al::isNerve(this, &sWanwanNrvAttackEnd)) {
            f32 newPitchDegree = 0.0f;
            f32 nextPitchDegree = mPitchDegree + 5.0f;
            mPitchDegree = nextPitchDegree;
            if (!(nextPitchDegree > newPitchDegree)) newPitchDegree = nextPitchDegree;
            mPitchDegree = newPitchDegree;
        }
        al::makeQuatFrontUp(al::getQuatPtr(this), mFrontDir, sead::Vector3f::ey);
        f32 pitchDegree = mPitchDegree;
        if (pitchDegree < 0.0f) al::rotateQuatXDirDegree(this, pitchDegree);
    }
}

void WanwanNrvReturn::execute(al::NerveKeeper* a1)
{
    ((Wanwan*)a1->mHost)->exeReturn();
}

void WanwanNrvAttack::execute(al::NerveKeeper* a1)
{
    sead::Vector3f attackEndTrans;
    sead::Vector3f attackDiff;
    sead::Vector3f vector;
    sead::Vector3f attackOffset;
    f32 y;
    Wanwan* host = (Wanwan*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "AttackLoop");
        al::startHitReaction(host, "\215\125\214\202\212\112\216\156" /* 攻撃開始 */);
        host->mAttackStartTrans = host->mRootTrans;
        host->mAttackStartTrans.y += 65.0f;
        attackDiff.setSub(host->mAttackEndTrans, host->mRootTrans);
        host->mAttackDir = attackDiff;
        y = host->mAttackDir.y;
        if (!(y > 0.0f)) y = 0.0f;
        host->mAttackDir.y = y;
        al::normalizeOrZero(&host->mAttackDir);
        attackOffset.setMul(host->mAttackDir, 81.0f + (f32)host->mChainGroup->mActorNum * 45.0f + 20.0f + 20.0f);
        vector = attackOffset;
        attackEndTrans.setAdd(host->mAttackStartTrans, vector);
        host->mAttackEndTrans = attackEndTrans;
        host->mMoveVelocity = sead::Vector3f::zero;
    }
    f32 rate = al::calcNerveRate(host, 8);
    al::lerpVec(al::getTransPtr(host), host->mAttackStartTrans, host->mAttackEndTrans, rate);
    host->updateChain(true);
    if (!al::isGreaterStep(host, 8)) return;
    al::setNerve(host, &sWanwanNrvAttackEnd);
}

Wanwan::Wanwan(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mChainGroup = NULL;
    mRoot = NULL;
    mBlowDownState = NULL;
    mRootTrans = *&sead::Vector3f::zero;
    mMoveVelocity = *&sead::Vector3f::zero;
    mAttackStartTrans = *&sead::Vector3f::zero;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mAttackEndTrans.x = sead::Vector3f::zero.x;
    mAttackEndTrans.y = y;
    mAttackEndTrans.z = z;
    mAttackDir = *&sead::Vector3f::ez;
    f32 y2 = sead::Vector3f::ez.y;
    f32 x5 = sead::Vector3f::ez.x;
    mFrontDir.z = sead::Vector3f::ez.z;
    mFrontDir.y = y2;
    mFrontDir.x = x5;
    f32 x6 = sead::Vector3f::zero.x;
    f32 z2 = sead::Vector3f::zero.z;
    mSuccessTargetTrans.y = sead::Vector3f::zero.y;
    mSuccessTargetTrans.x = x6;
    mSuccessTargetTrans.z = z2;
    mChainSwingFrame = 0;
    mPitchDegree = 0.0f;
}

bool WanwanRoot::isPressDown()
{
    return al::isNerve(this, &sWanwanRootNrvPressDown);
}

void WanwanNrvWait::execute(al::NerveKeeper* a1)
{
    Wanwan* host = (Wanwan*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        al::invalidateDrawClipping(host);
    }
    host->mMoveVelocity.y -= 6.0f;
    host->mMoveVelocity.setMul(host->mMoveVelocity, 0.9f);
    sead::Vector3f* transPtr = al::getTransPtr(host);
    transPtr->setAdd(*transPtr, host->mMoveVelocity);
    sead::Vector3f* trans = &al::getTrans(host);
    if (trans->y < host->mRootTrans.y + 65.0f) {
        al::getTransPtr(host)->y = host->mRootTrans.y + 65.0f;
        host->mMoveVelocity.y = 0.0f;
    }
    host->updateChain(false);
    if (rp::isPlayerStatueOnGround() || !al::isGreaterStep(host, 5)) return;
    al::setNerve(host, &sWanwanNrvAttackSign);
}

void WanwanNrvAttackEnd::execute(al::NerveKeeper* a1)
{
    Wanwan* host = (Wanwan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "AttackEnd");
    host->updateChain(true);
    if (!al::isGreaterEqualStep(host, 0x19)) return;
    al::setNerve(host, &sWanwanNrvReturn);
}

void WanwanNrvAttackSuccess::execute(al::NerveKeeper* a1)
{
    Wanwan* host = (Wanwan*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "AttackSuccess");
        al::setVelocityZero(host);
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        f32 x13 = playerTrans->x;
        f32 y = playerTrans->y;
        host->mSuccessTargetTrans.z = playerTrans->z;
        host->mSuccessTargetTrans.x = x13;
        host->mSuccessTargetTrans.y = y;
    }
    if (al::isLessEqualStep(host, 3)) al::turnVecToTarget(host, &host->mFrontDir, host->mSuccessTargetTrans, 180.0f);
    host->updateChain(false);
    if (!al::isGreaterEqualStep(host, 0x1E)) return;
    al::setNerve(host, &sWanwanNrvReturn);
}
