#include "Enemy/KuriboTail.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/EnemyStatePressDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/KuriboTailSearch.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/ItemAppearCountUpCoinAtStep.hpp"
#include "Item/ItemAppearCountUpCoinThree.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KuriboTailNrvAttack.hpp"
#include "Library/Nerve/KuriboTailNrvBlowDown.hpp"
#include "Library/Nerve/KuriboTailNrvFall.hpp"
#include "Library/Nerve/KuriboTailNrvHipDropDown.hpp"
#include "Library/Nerve/KuriboTailNrvJump.hpp"
#include "Library/Nerve/KuriboTailNrvJumpSign.hpp"
#include "Library/Nerve/KuriboTailNrvJumpWait.hpp"
#include "Library/Nerve/KuriboTailNrvLand.hpp"
#include "Library/Nerve/KuriboTailNrvPressDown.hpp"
#include "Library/Nerve/KuriboTailNrvSwitchWait.hpp"
#include "Library/Nerve/KuriboTailNrvTurn.hpp"
#include "Library/Nerve/KuriboTailNrvWalk.hpp"
#include "Library/Nerve/KuriboTailSearchNrvFall.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool KuriboTail::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    KuriboTailNrvHipDropDown* kuriboTailNrvHipDropDown;
    if (!al::isNerve(this, &sKuriboTailNrvPressDown) && !al::isNerve(this, &sKuriboTailNrvBlowDown) && !al::isNerve(this, &sKuriboTailNrvHipDropDown) && al::isSensorName(self, "Body")) {
        if (rp::isMsgPlayerHipDropAll(msg)) {
            kuriboTailNrvHipDropDown = &sKuriboTailNrvHipDropDown;
        } else {
            kuriboTailNrvHipDropDown = (KuriboTailNrvHipDropDown*)&sKuriboTailNrvPressDown;
        }
        if (rp::receiveMsgTrampleAndSetNerve(msg, other, self, this, kuriboTailNrvHipDropDown) || rp::tryReceiveMsgBlowDown(msg, other, self, mBlowDownState, &sKuriboTailNrvBlowDown)) return true;
    }
    return false;
}

void KuriboTail::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (!al::isNerve(this, &sKuriboTailNrvPressDown) && !al::isNerve(this, &sKuriboTailNrvBlowDown) && !al::isNerve(this, &sKuriboTailNrvHipDropDown)) {
        if (al::isSensorName(self, "Attack")) {
            al::sendMsg41(other, self);
            rp::sendMsgEnemyAttackUnlessTrampled(other, self);
        }
        if (al::isSensorName(self, "TailAttack") && al::isNerve(this, &sKuriboTailNrvAttack)) rp::sendMsgEnemyAttackUnlessTrampled(other, self);
    }
}

void KuriboTail::init(const al::ActorInitInfo& info)
{
    const char* objectName;
    void* blowDownState;
    void* hipDropDownState;
    f32 z;
    al::initActor(this, info);
    al::tryGetObjectName(&objectName, info);
    bool isNameBig = al::isEqualString(objectName, "KuriboTailBig");
    if (isNameBig) mIsBig = true;
    bool isSwitchA = al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this));
    if (!isSwitchA) {
        al::initNerve(this, &sKuriboTailNrvJumpSign, 2);
    } else {
        al::initNerve(this, &sKuriboTailNrvSwitchWait, 2);
    }
    bool isExistRail = al::isExistRail(info);
    if (isExistRail) {
        initRailKeeper(info);
        al::setRailPosToStart(this);
        al::turnQuatToDirection(this, al::getRailDir(this), 360.0f);
        f32 railLength = al::getRailTotalLength(this);
        f32 x30 = railLength * 0.0033333334f;
        f32 jumpNumBits = flt(toInt(x30 >= 0.0f ? x30 + 0.5f : x30 - 0.5f));
        (f32&)mJumpNum = jumpNumBits;
        f32 jumpDistance = railLength / (f32)bits(jumpNumBits);
        sead::Vector3f* trans = &al::getTrans(this);
        mStartTrans.x = trans->x;
        mStartTrans.y = trans->y;
        mStartTrans.z = trans->z;
        sead::Vector3f* railDir = &al::getRailDir(this);
        z = railDir->z;
        mJumpTarget.x = mStartTrans.x + jumpDistance * railDir->x;
        mJumpTarget.z = mStartTrans.z + jumpDistance * z;
    }
    if (!mIsBig) {
        blowDownState = new EnemyStateBlowDown(this, NULL, NULL, false);
    } else {
        EnemyStateBlowDownParam* blowDownParam = new EnemyStateBlowDownParam();
        mBlowDownParam = blowDownParam;
        field<f32>(blowDownParam, 0x0) = 2.8f;
        mBlowDownParam->mVelocityUp = 50.0f;
        mBlowDownParam->mDownStep = 0x1B;
        blowDownState = new EnemyStateBlowDown(this, mBlowDownParam, NULL, false);
    }
    mBlowDownState = (EnemyStateBlowDown*)blowDownState;
    al::initNerveState(this, (al::NerveStateBase*)blowDownState, &sKuriboTailNrvBlowDown, "state:Blow");
    if (!mIsBig) {
        hipDropDownState = new EnemyStatePressDown(this, NULL, NULL);
    } else {
        EnemyStatePressDownParam* hipDropDownParam = new EnemyStatePressDownParam();
        mHipDropDownParam = hipDropDownParam;
        field<s32>(hipDropDownParam, 0x10) = 0x1D;
        hipDropDownState = new EnemyStatePressDown(this, mHipDropDownParam, NULL);
    }
    mHipDropDownState = (EnemyStatePressDown*)hipDropDownState;
    al::initNerveState(this, (al::NerveStateBase*)hipDropDownState, &sKuriboTailNrvHipDropDown, "state:HipDropDown");
    if (!mIsBig) {
        rp::initItemCoin(this, info, 1);
    } else {
        rp::initItemCoin(this, info, 3);
    }
    rp::initItemKinokoSuper(this, info);
    rp::initItemSuperLeaf(this, info);
    makeActorAppeared();
}

void KuriboTail::control()
{
    sead::Vector3f accel;
    sead::Vector3f down;
    sead::Vector3f vector;
    if (!al::isNerve(this, &sKuriboTailNrvPressDown) && !al::isNerve(this, &sKuriboTailNrvBlowDown) && !al::isNerve(this, &sKuriboTailNrvHipDropDown)) {
        f32 x13 = -sead::Vector3f::ey.x;
        f32 x14 = -flt((s32)data_004305D8);
        down.z = -data_004305DC;
        down.x = x13;
        down.y = x14;
        vector.setMul(down, 0.7f);
        accel = vector;
        al::addVelocity(this, accel);
    }
}

void KuriboTailNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocityH;
    sead::Vector3f toTarget2;
    sead::Vector3f dir;
    sead::Vector3f trans;
    sead::Vector3f velocity;
    sead::Vector3f toTarget;
    f32 z;
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        sead::Vector3f* transPtr = &al::getTrans(host);
        f32 x5 = transPtr->x;
        f32 y = transPtr->y;
        trans.z = transPtr->z;
        trans.x = x5;
        trans.y = y;
        host->mJumpTarget.y = 0.0f;
        trans.y = 0.0f;
        toTarget.setSub(host->mJumpTarget, trans);
        f32 x10 = toTarget.x;
        f32 y2 = toTarget.y;
        z = toTarget.z;
        toTarget2.setSub(host->mJumpTarget, trans);
        dir = toTarget2;
        al::normalize(&dir);
        velocityH.setMul(dir, __builtin_sqrtf(x10 * x10 + y2 * y2 + z * z) * 0.01724138f);
        f32 y3 = velocityH.y;
        f32 x22 = velocityH.x;
        f32 z2 = velocityH.z;
        dir.x = x22;
        dir.y = y3;
        dir.z = z2;
        velocity.x = x22;
        velocity.y = 20.0f;
        velocity.z = z2;
        al::setVelocity(host, velocity);
        al::tryStartAction(host, "Jump");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailNrvJumpWait);
}

void KuriboTailNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    sead::Vector3f moveDir;
    KuriboTail* host = (KuriboTail*)a1->mHost;
    sead::Vector3f* railDir = &al::getRailDir(host);
    f32 x = railDir->x;
    f32 y = railDir->y;
    moveDir.z = railDir->z;
    moveDir.x = x;
    moveDir.y = y;
    if (!al::isLoopRail(host)) moveDir.setMul(moveDir, -1.0f);
    if (al::isFirstStep(host)) {
        sead::Vector3f* trans = &al::getTrans(host);
        host->mStartTrans.x = trans->x;
        host->mStartTrans.y = trans->y;
        host->mStartTrans.z = trans->z;
        f32 railLength = al::getRailTotalLength(host);
        s32 jumpNum = host->mJumpNum;
        host->mJumpTarget.x = host->mStartTrans.x + railLength / (f32)jumpNum * moveDir.x;
        host->mJumpTarget.z = host->mStartTrans.z + railLength / (f32)jumpNum * moveDir.z;
        sead::Quatf* quatPtr = al::getQuatPtr(host);
        sead::Quatf* quat = &al::getQuat(host);
        f32 x18 = flt((s32)data_004305D8);
        f32 x19 = data_004305DC;
        up.x = sead::Vector3f::ey.x;
        up.y = x18;
        up.z = x19;
        al::rotateQuatRadian(quatPtr, *quat, up, 0.0017453292f);
        if (!host->mIsBig) {
            al::tryStartAction(host, "Walk");
            host->mTurnSpeed = 10.0f;
            host->mTurnStep = 0x19;
        } else {
            al::tryStartAction(host, "Turn");
            host->mTurnSpeed = 3.0f;
            host->mTurnStep = 0x3C;
        }
    }
    if (!al::isOnGround(host, 0)) {
        al::setNerve(host, &sKuriboTailNrvFall);
        return;
    }
    al::turnQuatToDirection(host, moveDir, host->mTurnSpeed);
    if (al::isGreaterStep(host, host->mTurnStep)) al::setNerve(host, &sKuriboTailNrvJumpSign);
}

void KuriboTail::setEnemyCounter(EnemyCounter* counter)
{
    mEnemyCounter = counter;
}

void KuriboTailNrvAttack::execute(al::NerveKeeper* a1)
{
    sead::Vector3f moveDir;
    f32 z;
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Attack");
    if (al::isActionEnd(host)) {
        if (host->mJumpCount == host->mJumpNum) {
            host->mJumpCount = 0;
            al::reverseRail(host);
            al::setNerve(host, &sKuriboTailNrvTurn);
            return;
        }
        sead::Vector3f* railDir = &al::getRailDir(host);
        f32 x13 = railDir->x;
        f32 y = railDir->y;
        moveDir.z = railDir->z;
        moveDir.x = x13;
        moveDir.y = y;
        if (!al::isLoopRail(host)) moveDir.setMul(moveDir, -1.0f);
        f32 railLength = al::getRailTotalLength(host);
        s32 jumpNum = host->mJumpNum;
        s32 nextJumpCount = host->mJumpCount + 1;
        z = host->mStartTrans.z;
        host->mJumpTarget.x = host->mStartTrans.x + (f32)nextJumpCount * railLength / (f32)jumpNum * moveDir.x;
        host->mJumpTarget.z = z + (f32)nextJumpCount * railLength / (f32)jumpNum * moveDir.z;
        al::setNerve(host, &sKuriboTailNrvWalk);
    }
}

void KuriboTailSearch::startBySwitch()
{
    al::invalidateClipping(this);
    al::setNerve(this, &sKuriboTailSearchNrvFall);
    makeActorAppeared();
}

void KuriboTail::initAfterPlacement()
{
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f* trans = &al::getTrans(this);
    f32 x = trans->x;
    f32 y = trans->y;
    arrowStart.z = trans->z;
    arrowStart.x = x;
    arrowStart.y = y;
    arrowStart.y = y + 200.0f;
    arrow.x = 0.0f;
    arrow.y = -500.0f;
    arrow.z = 0.0f;
    al::getFirstPolyOnArrow(al::getTransPtr(this), NULL, arrowStart, arrow, NULL, NULL);
}

void al::setRailPosToStart(al::LiveActor* actor)
{
    actor->mRailKeeper->mRailRider->moveToRailStart();
}

KuriboTail::KuriboTail(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStartTrans.x = 0.0f;
    mStartTrans.y = 0.0f;
    mStartTrans.z = 0.0f;
    mWalkStep = 0x1E;
    mTurnStep = 0x19;
    mTurnSpeed = 10.0f;
    mJumpNum = 0;
    mJumpCount = 0;
    unk84 = 0.0f;
    mJumpTarget.x = 0.0f;
    mJumpTarget.y = 0.0f;
    mJumpTarget.z = 0.0f;
    mIsBig = false;
    mBlowDownState = NULL;
    mBlowDownParam = NULL;
    mHipDropDownState = NULL;
    mHipDropDownParam = NULL;
    mEnemyCounter = NULL;
}

void KuriboTailNrvBlowDown::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) {
        EnemyStateBlowDown* blowDownState = host->mBlowDownState;
        if (!host->mIsBig) {
            rp::appearCoinByBlowDown(host, blowDownState);
        } else {
            rp::appearCountUpCoinThreeByBlowDown(host, blowDownState);
        }
    } else {
        sead::Quatf* quat = &al::getQuat(host);
        rp::appearItemSuperLeaf(host, al::getTrans(host), *quat);
        al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    host->kill();
}

void KuriboTailNrvFall::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "JumpWait");
        al::setVelocityZero(host);
    }
    if (!al::isOnGround(host, 0)) return;
    al::setNerve(host, &sKuriboTailNrvJump);
}

void KuriboTailNrvLand::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        host->mJumpCount++;
        al::tryStartAction(host, "Land");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailNrvAttack);
}

void KuriboTailNrvSwitchWait::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::setNerve(host, &sKuriboTailNrvJumpSign);
}

void KuriboTailNrvWalk::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    bool isFirstStep = al::isFirstStep(host);
    if (isFirstStep) {
        al::tryStartAction(host, "Walk");
        host->mWalkStep = host->mIsBig ? 0x3C : 0x1E;
    }
    bool isOnGround = al::isOnGround(host, 0);
    if (!isOnGround) {
        al::setNerve(host, &sKuriboTailNrvFall);
        return;
    }
    bool isWalkEnd = al::isGreaterStep(host, host->mWalkStep);
    if (!isWalkEnd) return;
    al::setNerve(host, &sKuriboTailNrvJumpSign);
}

void KuriboTailNrvJumpSign::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "JumpSign");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKuriboTailNrvJump);
}

void KuriboTailNrvJumpWait::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "JumpWait");
    if (!al::isOnGround(host, 0)) return;
    al::setNerve(host, &sKuriboTailNrvLand);
}

void KuriboTailNrvPressDown::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::setVelocityZero(host);
        al::tryStartAction(host, "PressDown");
    }
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) {
        if (!host->mIsBig) {
            rp::tryAppearCountUpCoinAtStep7(host);
        } else {
            rp::tryAppearCountUpCoinThreeAtStep(host, 0xC);
        }
    }
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    EnemyCounter* enemyCounter2 = host->mEnemyCounter;
    if (enemyCounter2 && enemyCounter2->mIsItemMemberNext) {
        sead::Quatf* quat = &al::getQuat(host);
        rp::appearItemSuperLeaf(host, al::getTrans(host), *quat);
        al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    host->kill();
}

void KuriboTailNrvHipDropDown::execute(al::NerveKeeper* a1)
{
    KuriboTail* host = (KuriboTail*)a1->mHost;
    EnemyCounter* enemyCounter = host->mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) {
        if (!host->mIsBig) {
            rp::tryAppearCountUpCoinAtStep7(host);
        } else {
            rp::tryAppearCountUpCoinThreeAtStep(host, 0xC);
        }
    }
    if (!al::updateNerveState(host)) return;
    EnemyCounter* enemyCounter2 = host->mEnemyCounter;
    if (enemyCounter2 && enemyCounter2->mIsItemMemberNext) {
        sead::Quatf* quat = &al::getQuat(host);
        rp::appearItemSuperLeaf(host, al::getTrans(host), *quat);
        al::startHitReaction(host, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    host->kill();
}
