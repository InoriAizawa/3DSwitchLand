#include "Enemy/Sokuten.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyAttackUnlessTrampled.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyMsgUtil.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ClippingActorInfoList.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/SokutenNrvBlowDown.hpp"
#include "Library/Nerve/SokutenNrvFlip.hpp"
#include "Library/Nerve/SokutenNrvJump.hpp"
#include "Library/Nerve/SokutenNrvLand.hpp"
#include "Library/Nerve/SokutenNrvPressDown.hpp"
#include "Library/Nerve/SokutenNrvStop.hpp"
#include "Library/Nerve/SokutenNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerTrampleMsg.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool rp::trySetShadowLengthAllByArg(al::LiveActor* actor, const al::ActorInitInfo& info, s32 argIndex, bool isKeepShown)
{
    f32 shadowLength;
    bool v = al::isExistShadow(actor);
    if (v) {
        shadowLength = -1.0f;
        al::tryGetArg(&shadowLength, info, argIndex);
        if (!(shadowLength <= 0.0f)) {
            al::showShadow(actor);
            al::setShadowLengthAll(actor, shadowLength);
            return true;
        }
        if (!isKeepShown) al::hideShadow(actor);
        v = false;
    }
    return v;
}

void Sokuten::calcTransFromGridPos(sead::Vector3f* trans, const SokutenGridPos& gridPos)
{
    f32 x = mInitQuat.x;
    f32 w = mInitQuat.w;
    f32 y = mInitQuat.y;
    f32 z = mInitQuat.z;
    f32 x2 = (f32)gridPos.mX * 200.0f;
    f32 gridOffsetZ = (f32)gridPos.mZ * 200.0f;
    f32 rotatedZ = x * 0.0f - y * x2 + w * gridOffsetZ;
    f32 rotatedY = z * x2 - x * gridOffsetZ + w * 0.0f;
    f32 rotatedX = y * gridOffsetZ - z * 0.0f + w * x2;
    f32 rotatedW = -(x * x2) - y * 0.0f - z * gridOffsetZ;
    trans->x = rotatedX * w - rotatedY * z + rotatedZ * y - rotatedW * x;
    trans->y = rotatedY * mInitQuat.w + rotatedX * mInitQuat.z - rotatedZ * mInitQuat.x - rotatedW * mInitQuat.y;
    trans->z = rotatedY * mInitQuat.x - rotatedX * mInitQuat.y + rotatedZ * mInitQuat.w - rotatedW * mInitQuat.z;
    trans->setAdd(*trans, mInitTrans);
}

bool Sokuten::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isMsg9(msg)) {
        if (!al::isMsgPlayerTrample(msg) && !rp::isMsgPlayerHipDropAll(msg)) {
            if (!rp::isMsgBlowDown(msg)) {
                isReceived = al::isMsgKillerAttack(msg);
                if (!isReceived) return isReceived;
            }
            if (!al::isNerve(this, &sSokutenNrvBlowDown) && !al::isNerve(this, &sSokutenNrvPressDown)) goto L74;
            return false;
        }
        if (al::isNerve(this, &sSokutenNrvBlowDown) || al::isNerve(this, &sSokutenNrvPressDown) || mIsTop) return false;
        if (al::isMsgPlayerTrample(msg)) {
            isReceived = rp::isMsgPlayerTrample(msg, other, self);
            if (!isReceived) return isReceived;
        }
    } else {
        if (mIsTop) {
            if (al::isNerve(this, &sSokutenNrvBlowDown) || al::isNerve(this, &sSokutenNrvPressDown)) return false;
            goto L74;
        }
        if (al::isNerve(this, &sSokutenNrvBlowDown) || al::isNerve(this, &sSokutenNrvPressDown) || mIsTop) return false;
        if (al::isMsgPlayerTrample(msg)) {
            isReceived = rp::isMsgPlayerTrample(msg, other, self);
            if (!isReceived) return isReceived;
        }
    }
    rp::startHitReactionAttackerByMsg(msg, self, other);
    al::setNerve(this, &sSokutenNrvPressDown);
    isReceived = true;
    return isReceived;
L74:;
    rp::startBlowDownByMsg(msg, other, self, mStateBlowDown);
    al::setNerve(this, &sSokutenNrvBlowDown);
    return true;
}

void Sokuten::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sSokutenNrvBlowDown) || al::isNerve(this, &sSokutenNrvPressDown) || rp::trySendMsgPush(self, other) || !al::isSensorName(self, "Attack")) return;
    rp::sendMsgEnemyAttackUnlessTrampled(other, self);
}

void Sokuten::initAfterPlacement()
{
    sead::Vector3f raisedTrans;
    sead::Vector3f scaledUp;
    sead::Vector3f upOffset;
    sead::Vector3f up;
    sead::Vector3f checkStart;
    sead::Vector3f checkDir;
    sead::Vector3f scaledDown;
    mMtxConnector = new al::MtxConnector();
    al::calcUpDirByQuat(&up, this);
    scaledDown.setMul(up, -150.0f);
    checkDir = scaledDown;
    sead::Vector3f* trans = &al::getTrans(this);
    scaledUp.setMul(up, 50.0f);
    upOffset = scaledUp;
    raisedTrans.setAdd(*trans, upOffset);
    checkStart = raisedTrans;
    al::attachMtxConnectorToCollision(mMtxConnector, this, checkStart, checkDir);
}

bool Sokuten::findNextGridPosOnRail()
{
    SokutenGridPos railGridPos;
    s32 newGridX;
    s32 gridX;
    s32 gridZ;
    f32 moveLengthMax = al::getRailTotalLength(this);
    f32 movedLength = 0.0f;
    if (!al::isClosedRail(this)) moveLengthMax *= 2.0f;
    if (movedLength < moveLengthMax) {
        f32 zero_ = movedLength;
        for (;;) {
            al::moveRailTurn(this, 100.0f, zero_);
            movedLength += 200.0f;
            calcGridPosFromTrans(&railGridPos, al::getRailPos(this));
            gridX = mGridPos.mX;
            gridZ = mGridPos.mZ;
            f32 diffX = (f32)(railGridPos.mX - gridX);
            f32 diffZ = (f32)(railGridPos.mZ - gridZ);
            if (!(diffX > zero_)) diffX = -diffX;
            if (!(diffZ > zero_)) diffZ = -diffZ;
            s32 gridDistance = toInt(diffX + diffZ);
            if (gridDistance == 1) {
                mNextGridPos.mX = railGridPos.mX;
                s32 nextZ = railGridPos.mZ;
                mNextGridPos.mZ = nextZ;
                s32 nextX = mNextGridPos.mX;
                s32 currentX = mGridPos.mX;
                if (nextX < currentX) {
                    mDir = 2;
                    if (nextX != currentX) return true;
                } else if (nextX > currentX) {
                    mDir = 0;
                    return true;
                }
                if (mGridPos.mZ < nextZ) {
                    mDir = 3;
                } else {
                    mDir = 1;
                }
                return true;
            }
            if (gridDistance >= 2) break;
            if (!(movedLength < moveLengthMax)) return false;
        }
        s32 railGridX = railGridPos.mX;
        if (railGridX < gridX) {
            newGridX = gridX - 1;
            mDir = 2;
            if (railGridX == gridX) goto L63;
        } else {
            if (railGridX <= gridX) goto L63;
            newGridX = gridX + 1;
            mDir = 0;
        }
        mNextGridPos.mX = newGridX;
        goto L41;
    L63:;
        if (gridZ < railGridPos.mZ) {
            mNextGridPos.mZ = gridZ + 1;
            mDir = 3;
        } else {
            mNextGridPos.mZ = gridZ - 1;
            mDir = 1;
        }
        newGridX = mNextGridPos.mX;
    L41:;
        s32 nextGridX = newGridX;
        if (nextGridX < gridX) {
            mDir = 2;
            if (nextGridX != gridX) goto L49;
        } else if (nextGridX > gridX) {
            mDir = 0;
            goto L49;
        }
        if (gridZ < mNextGridPos.mZ) {
            mDir = 3;
        } else {
            mDir = 1;
        }
    L49:;
        al::moveRailTurn(this, -100.0f, zero_);
        return true;
    }
    return false;
}

void Sokuten::init(const al::ActorInitInfo& info)
{
    s32 topArg;
    s32 moveWidth[2];
    al::initActor(this, info);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    sead::Quatf* quat = &al::getQuat(this);
    mInitQuat.x = quat->x;
    mInitQuat.y = quat->y;
    mInitQuat.z = quat->z;
    mInitQuat.w = quat->w;
    mTrans = mInitTrans;
    mQuat = mInitQuat;
    mQuat.w = mInitQuat.w;
    topArg = -1;
    al::tryGetArg0(&topArg, info);
    s32 isTop = topArg;
    if (isTop != 0) isTop = 1;
    mIsTop = isTop;
    mIsNextTop = isTop == 0 ? 1 : 0;
    field<f32>(moveWidth, 0x0) = 400.0f;
    al::tryGetArg1((f32*)moveWidth, info);
    mMaxGridX = toInt(0.5f + field<f32>(moveWidth, 0x0) * 0.005f);
    rp::trySetShadowLengthAllByArg(this, info, 8, true);
    al::initNerve(this, &sSokutenNrvWait, 1);
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sSokutenNrvBlowDown, "state:BlowDown");
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    bool isExistRail = al::isExistRail(this);
    if (isExistRail) {
        al::setRailPosToNearestPos(this, al::getTrans(this));
        calcGridPosFromTrans(&mGridPos, al::getRailPos(this));
        calcTransFromGridPos(al::getTransPtr(this), mGridPos);
    }
    makeActorAppeared();
}

void Sokuten::control()
{
    if (!al::isNerve(this, &sSokutenNrvBlowDown)) {
        al::setTrans(this, mTrans);
        al::updatePoseQuat(this, mQuat);
        al::MtxConnector* mtxConnector = mMtxConnector;
        if (mtxConnector) al::connectPoseQT(this, mtxConnector);
    }
}

void SokutenNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f negSideDir;
    sead::Vector3f sideDir;
    sead::Vector3f frontDir;
    sead::Quatf targetQuat;
    sead::Vector3f upDir;
    sead::Vector3f backDir;
    Sokuten* host = (Sokuten*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) al::tryStartAction(host, host->mIsTop ? "JumpTop" : "JumpBottom");
    s32 dir = host->mDir;
    al::calcQuatAxes(host->mInitQuat, &sideDir, &upDir, &frontDir);
    if (dir == 0) {
        targetQuat = host->mInitQuat;
    } else if (dir == 1) {
        al::makeQuatUpFront(&targetQuat, upDir, sideDir);
    } else if (dir == 2) {
        f32 backY = -frontDir.y;
        f32 backZ = -frontDir.z;
        backDir.x = -frontDir.x;
        backDir.y = backY;
        backDir.z = backZ;
        al::makeQuatUpFront(&targetQuat, upDir, backDir);
    } else if (dir == 3) {
        f32 negSideY = -sideDir.y;
        f32 negSideZ = -sideDir.z;
        negSideDir.x = -sideDir.x;
        negSideDir.y = negSideY;
        negSideDir.z = negSideZ;
        al::makeQuatUpFront(&targetQuat, upDir, negSideDir);
    }
    host->calcTransFromGridPos(&host->mTrans, host->mGridPos);
    al::slerpQuat(&host->mQuat, host->mJumpStartQuat, targetQuat, al::calcNerveSmoothRate(host, 0xA));
    bool isEnd = al::isActionEnd(host);
    if (isEnd) al::setNerve(host, &sSokutenNrvLand);
}

void SokutenNrvWait::execute(al::NerveKeeper* a1)
{
    ((Sokuten*)a1->mHost)->exeWait();
}

Sokuten::Sokuten(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMtxConnector = NULL;
    mStateBlowDown = NULL;
    f32 unitY = flt((s32)data_00430504);
    f32 unitZ = data_00430508;
    f32 unitW = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = unitY;
    mInitQuat.z = unitZ;
    mInitQuat.w = unitW;
    mInitTrans = *&sead::Vector3f::zero;
    f32 unitY2 = flt((s32)data_00430504);
    f32 unitZ2 = data_00430508;
    f32 unitW2 = flt((s32)data_0043050C);
    mQuat.x = sead::Quatf::unit.x;
    mQuat.y = unitY2;
    mQuat.z = unitZ2;
    mQuat.w = unitW2;
    f32 zeroY = sead::Vector3f::zero.y;
    f32 zeroX = sead::Vector3f::zero.x;
    mTrans.z = sead::Vector3f::zero.z;
    mTrans.y = zeroY;
    mTrans.x = zeroX;
    mGridPos = *&sSokutenGridPosZero;
    f32 zeroGridZ = flt(sSokutenGridPosZero.mZ);
    (f32&)mNextGridPos.mX = flt(sSokutenGridPosZero.mX);
    (f32&)mNextGridPos.mZ = zeroGridZ;
    mDir = 0;
    mMinGridX = 0;
    mMaxGridX = 2;
    mIsTop = true;
    mIsNextTop = false;
}

void SokutenNrvFlip::execute(al::NerveKeeper* a1)
{
    sead::Vector3f startTrans;
    sead::Vector3f endTrans;
    bool isTop;
    Sokuten* host = (Sokuten*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) {
        host->mIsNextTop = !host->mIsTop ? 1 : 0;
        al::tryStartAction(host, host->mIsTop ? "FlipBottom" : "FlipTop");
    }
    f32 rate = al::calcNerveRate(host, 0xF);
    host->calcTransFromGridPos(&startTrans, host->mGridPos);
    host->calcTransFromGridPos(&endTrans, host->mNextGridPos);
    al::lerpVec(&host->mTrans, startTrans, endTrans, rate);
    if (!host->mIsNextTop) {
        isTop = al::isLessStep(host, 7);
    } else {
        isTop = al::isGreaterEqualStep(host, 7);
    }
    host->mIsTop = isTop;
    bool isEnd = al::isGreaterEqualStep(host, 0xF);
    if (!isEnd) return;
    host->mGridPos = host->mNextGridPos;
    al::setNerve(host, &sSokutenNrvWait);
}

void SokutenNrvLand::execute(al::NerveKeeper* a1)
{
    Sokuten* host = (Sokuten*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) al::tryStartAction(host, host->mIsTop ? "LandTop" : "LandBottom");
    bool isEnd = al::isActionEnd(host);
    if (!isEnd) return;
    al::setNerve(host, &sSokutenNrvFlip);
}

void SokutenNrvStop::execute(al::NerveKeeper* a1)
{

}

void SokutenNrvBlowDown::execute(al::NerveKeeper* a1)
{
    Sokuten* host = (Sokuten*)a1->mHost;
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void SokutenNrvPressDown::execute(al::NerveKeeper* a1)
{
    Sokuten* host = (Sokuten*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "PressDown");
    rp::tryAppearCountUpCoinAtStep7(host);
    if (!al::isActionEnd(host)) return;
    al::startHitReactionDeath(host);
    host->kill();
}

void Sokuten::calcGridPosFromTrans(SokutenGridPos* gridPos, const sead::Vector3f& trans)
{
    sead::Vector3f localTrans;
    localTrans.setSub(trans, mInitTrans);
    f32 quatZ = mInitQuat.z;
    f32 diffY = localTrans.y;
    f32 quatX = mInitQuat.x;
    f32 diffZ = localTrans.z;
    f32 x6 = localTrans.x;
    f32 quatY = mInitQuat.y;
    f32 quatW = mInitQuat.w;
    f32 rotatedX = quatZ * diffY - quatY * diffZ + quatW * x6;
    f32 x8 = quatX * diffZ - quatZ * x6 + quatW * diffY;
    f32 rotatedW = quatX * x6 + quatY * diffY + quatZ * diffZ;
    f32 rotatedZ = quatY * x6 - quatX * diffY + quatW * diffZ;
    f32 localX = rotatedX * quatW + x8 * quatZ - rotatedZ * quatY + rotatedW * quatX;
    localTrans.x = localX;
    localTrans.y = x8 * quatW - rotatedX * quatZ + rotatedZ * quatX + rotatedW * quatY;
    f32 localZ = rotatedX * mInitQuat.y - x8 * mInitQuat.x + rotatedZ * mInitQuat.w + rotatedW * mInitQuat.z;
    f32 roundOffset = 0.5f;
    gridPos->mX = toInt((localX > 0.0f ? roundOffset : -0.5f) + localX * 0.005f);
    if (!(localZ > 0.0f)) roundOffset = -0.5f;
    gridPos->mZ = toInt(roundOffset + localZ * 0.005f);
}
