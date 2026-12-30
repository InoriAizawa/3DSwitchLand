#include "Enemy/SamboHeadParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBody.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/SamboHead.hpp"
#include "Enemy/SamboHeadAppear.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Item/ItemStateOnGround.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/Effect.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsg41.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SamboBodyNrvBlowDownByHead.hpp"
#include "Library/Nerve/SamboHeadNrvAppear.hpp"
#include "Library/Nerve/SamboHeadNrvBlowDown.hpp"
#include "Library/Nerve/SamboHeadNrvFall.hpp"
#include "Library/Nerve/SamboHeadNrvLand.hpp"
#include "Library/Nerve/SamboHeadNrvMoveRail.hpp"
#include "Library/Nerve/SamboHeadNrvRise.hpp"
#include "Library/Nerve/SamboHeadNrvStand.hpp"
#include "Library/Nerve/SamboHeadNrvSwitchWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/WoodBoxTrace.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003BC414;
extern s32 data_003BC418;
extern u8 data_003BC41C[];

void SamboBody::blowDownByHead(s32 index, u32 msg)
{
    sead::Vector3f blowDir;
    mBlowDownMsg = msg;
    al::calcSideDirByQuat(&blowDir, this);
    al::rotateVectorDegreeY(&blowDir, (f32)index * 50.0f);
    al::setVelocityBlowDir(this, blowDir, 10.0f, 43.0f);
    al::setNerve(this, &sSamboBodyNrvBlowDownByHead);
}

bool SamboHead::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (mInvincibleTimer == 0 && !al::isNerve(this, &sSamboHeadNrvBlowDown)) {
        isReceived = al::isSensorName(self, "Body");
        if (isReceived) {
            if (rp::tryReceiveMsgBlowDown(msg, other, self, mStateBlowDown, &sSamboHeadNrvBlowDown)) {
                isReceived = true;
            } else {
                isReceived = al::isMsg9(msg);
                if (isReceived) {
                    rp::startBlowDownByMsg(msg, other, self, mStateBlowDown);
                    al::setNerve(this, &sSamboHeadNrvBlowDown);
                    return true;
                }
            }
        }
    } else {
        isReceived = false;
    }
    return isReceived;
}

void SamboHead::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sSamboHeadNrvBlowDown) || !al::isSensorName(self, "Attack") || !al::isSensorPlayer(other)) return;
    al::sendMsg41(other, self);
    al::sendMsgEnemyAttack(other, self);
}

void SamboHeadNrvFall::execute(al::NerveKeeper* a1)
{
    ((SamboHead*)a1->mHost)->exeFall();
}

void SamboHead::initAfterPlacement()
{
    sead::Vector3f towerStartWork;
    sead::Vector3f towerStartOffsetWork;
    sead::Vector3f towerLineWork;
    sead::Vector3f startWork;
    sead::Vector3f towerStartOffset;
    sead::Vector3f towerStartTrans;
    sead::Vector3f towerLineOffset;
    sead::Vector3f startOffsetWork;
    sead::Vector3f startOffset;
    sead::Vector3f upDir;
    sead::Vector3f startTrans;
    sead::Vector3f lineOffset;
    sead::Vector3f lineWork;
    if (!al::isExistRail(this)) {
        upDir.x = 0.0f;
        upDir.y = 1.0f;
        upDir.z = 0.0f;
        al::calcUpDirByQuat(&upDir, this);
        mMtxConnector = new al::MtxConnector();
        if (!al::isNerve(this, &sSamboHeadNrvSwitchWait)) {
            lineWork.setMul(upDir, -500.0f);
            lineOffset = lineWork;
            sead::Vector3f* trans = &al::getTrans(this);
            startOffsetWork.setMul(upDir, 50.0f);
            startOffset = startOffsetWork;
            startWork.setAdd(*trans, startOffset);
            startTrans = startWork;
            al::attachMtxConnectorToCollision(mMtxConnector, this, startTrans, lineOffset);
            return;
        }
        towerLineWork.setMul(upDir, -500.0f);
        towerLineOffset = towerLineWork;
        sead::Vector3f* curTrans = &al::getTrans(this);
        towerStartOffsetWork.setMul(upDir, 50.0f + (f32)mBodyNum * 115.0f);
        towerStartOffset = towerStartOffsetWork;
        towerStartWork.setAdd(*curTrans, towerStartOffset);
        towerStartTrans = towerStartWork;
        al::attachMtxConnectorToCollision(mMtxConnector, this, towerStartTrans, towerLineOffset);
    }
}

void SamboHead::init(const al::ActorInitInfo& info)
{
    sead::Vector3f bodyTrans;
    sead::Vector3f headTrans;
    al::FunctorBase offFunctor;
    al::FunctorBase onFunctor;
    al::tryGetArg0(&mBodyNum, info);
    al::initSubActorKeeper(this, info, NULL, mBodyNum);
    al::initActorWithArchiveName(this, info, "SamboHead", NULL);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    al::tryGetArg1(&mMoveSpeed, info);
    al::tryGetArg2(&mTurnWaitTime, info);
    al::setClippingInfo(this, NULL, 200.0f + (f32)mBodyNum * 115.0f);
    rp::initItemCoin(this, info, 1);
    al::offCollide(this);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 transX = trans->x;
    f32 transY = trans->y;
    headTrans.z = trans->z;
    headTrans.x = transX;
    sead::Vector3f* initTrans = &al::getTrans(this);
    mInitTrans.x = initTrans->x;
    mInitTrans.y = initTrans->y;
    mInitTrans.z = initTrans->z;
    mBodies = (SamboBody**)operator new[](mBodyNum << 2);
    mIsBodyBlownDown = (bool*)operator new[](mBodyNum);
    for (s32 i = 0; mBodyNum > i; i++) {
        void* body = operator new(0x6C);
        void* newBody = body;
        if (newBody) {
            new (newBody) SamboBody("\203\124\203\223\203\173\223\267\221\314" /* サンボ胴体 */);
            body = newBody;
        }
        mBodies[i] = (SamboBody*)body;
        SamboBody* bodies = mBodies[i];
        bodies->init(info);
        mBodies[i]->mHead = this;
        al::registerSubActorSyncClipping(this, mBodies[i]);
        mIsBodyBlownDown[i] = false;
    }
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "Appear", &mInitTrans);
    al::setEffectFollowPosPtr(&((al::IUseEffectKeeper&)*this), "Move", &mMoveEffectTrans);
    al::setEffectNamedMtxPtr(&((al::IUseEffectKeeper&)*this), "Land", &mLandMtx);
    if (!al::isValidStageSwitchAppear(&((al::IUseStageSwitch&)*this))) {
        s32 bodyNum = mBodyNum;
        for (s32 j = 0; bodyNum > j; j++) {
            f32 bodyZ = headTrans.z;
            bodyTrans.x = headTrans.x;
            bodyTrans.y = transY + (f32)j * 115.0f;
            bodyTrans.z = bodyZ;
            al::setTrans(mBodies[j], bodyTrans);
            al::rotateQuatYDirDegree(mBodies[j], (f32)(j * 0x32));
            SamboBody* bodies2 = mBodies[j];
            bodies2->makeActorAppeared();
            mBodies[j]->startWait();
            bodyNum = mBodyNum;
        }
        headTrans.y = transY + (f32)bodyNum * 115.0f;
        al::setTrans(this, headTrans);
        al::initNerve(this, &sSamboHeadNrvAppear, 1);
    } else {
        al::initNerve(this, &sSamboHeadNrvSwitchWait, 1);
    }
    EnemyStateBlowDown* stateBlowDown = new EnemyStateBlowDown(this, NULL, NULL, false);
    mStateBlowDown = stateBlowDown;
    al::initNerveState(this, (al::NerveStateBase*)stateBlowDown, &sSamboHeadNrvBlowDown, "state:BlowDown");
    copy<2>(&offFunctor.mFunction, (void*)data_003BC41C);
    field<s32>(&offFunctor, 0x0) = (s32)data_003D5E5C;
    offFunctor.mObject = this;
    s32 onFunctorMember = data_003BC414;
    s32 onFunctorAdjust = data_003BC418;
    field<s32>(&onFunctor, 0x0) = (s32)data_003D5E5C;
    onFunctor.mObject = this;
    onFunctor.mFunction = onFunctorMember;
    onFunctor.mFunctionAdjustment = onFunctorAdjust;
    if (!al::listenStageSwitchOnOffAppear(&((al::IUseStageSwitch&)*this), onFunctor, offFunctor)) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

void SamboHead::kill()
{
    sead::Vector3f upDir;
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 upZ = -gravity->z;
    f32 upY = -gravity->y;
    upDir.x = -gravity->x;
    upDir.y = upY;
    upDir.z = upZ;
    rp::appearPopCoin(this, al::getTrans(this), upDir, false);
    al::LiveActor::kill();
}

void SamboHead::control()
{
    s32 poseWork[6];
    s32 invincibleTimer = mInvincibleTimer;
    if (invincibleTimer > 0) mInvincibleTimer = invincibleTimer - 1;
    if (!al::isNerve(this, &sSamboHeadNrvSwitchWait) && !al::isNerve(this, &sSamboHeadNrvRise) && !al::isNerve(this, &sSamboHeadNrvBlowDown) && !al::isNerve(this, &sSamboHeadNrvFall)) {
        s32 i = 0;
        if (mBodyNum > 0) {
            while (!mBodies[i]->isBlowDown() || mIsBodyBlownDown[i]) {
                i++;
                if (mBodyNum <= i) goto L2E;
            }
            mIsBodyBlownDown[i] = true;
            al::setNerve(this, &sSamboHeadNrvFall);
            if (!al::isExistRail(this)) return;
            s32 bodyNum = mBodyNum;
            s32 searchIndex = i + 1;
            s32 upperNum = 0;
            s32 lowestIndex = bodyNum - 1;
            if (bodyNum > searchIndex) {
                do {
                    if (!mBodies[searchIndex]->isBlowDownOrDead() && lowestIndex > searchIndex) lowestIndex = searchIndex;
                    searchIndex++;
                } while (mBodyNum > searchIndex);
            }
            sead::Vector3f* trans = &al::getTrans(this);
            s32 transX = bits(trans->x);
            s32 transY = bits(trans->y);
            field<s32>(poseWork, 0x8) = bits(trans->z);
            field<s32>(poseWork, 0x0) = transX;
            field<s32>(poseWork, 0x4) = transY;
            sead::Vector3f* lowestTrans = &al::getTrans(mBodies[lowestIndex]);
            f32 lowestY = lowestTrans->y;
            s32 bodyIndex = i + 1;
            if (mBodyNum > bodyIndex) {
                do {
                    if (!mBodies[bodyIndex]->isBlowDownOrDead()) {
                        s32 transZ = field<s32>(poseWork, 0x8);
                        field<s32>(poseWork, 0xC) = field<s32>(poseWork, 0x0);
                        field<f32>(poseWork, 0x10) = lowestY + (f32)upperNum * 115.0f;
                        field<s32>(poseWork, 0x14) = transZ;
                        al::setTrans(mBodies[bodyIndex], *(sead::Vector3f*)((s32)poseWork + 0xC));
                        upperNum++;
                    }
                    bodyIndex++;
                } while (mBodyNum > bodyIndex);
                if (upperNum != 0) {
                    field<f32>(poseWork, 0x4) = lowestY + (f32)upperNum * 115.0f;
                    goto L7F;
                }
            }
            field<s32>(poseWork, 0x4) = bits(mPrevTrans.y);
        L7F:;
            al::setTrans(this, *(sead::Vector3f*)poseWork);
            return;
        }
    L2E:;
        if (!al::isExistRail(this)) {
            al::setTrans(this, mInitTrans);
            sead::Quatf* quat = &al::getQuat(this);
            s32 quatX = bits(quat->x);
            s32 quatY = bits(quat->y);
            s32 quatZ = bits(quat->z);
            field<s32>(poseWork, 0xC) = bits(quat->w);
            field<s32>(poseWork, 0x0) = quatX;
            field<s32>(poseWork, 0x4) = quatY;
            field<s32>(poseWork, 0x8) = quatZ;
            al::connectPoseQT(this, mMtxConnector);
            al::setQuat(this, *(sead::Quatf*)poseWork);
        }
        updateBodyTrans();
    }
}

SamboHead::SamboHead(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBodies = NULL;
    mMtxConnector = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mInitTrans.x = sead::Vector3f::zero.x;
    mInitTrans.y = y;
    mInitTrans.z = z;
    mBodyNum = 3;
    mLandBodyIndex = 0;
    nn::math::MTX34Copy(&mLandMtx, &sIdentityMatrix34);
    mMoveSpeed = 5.0f;
    mTurnWaitTime = 0x1E;
    mInvincibleTimer = 0xF;
    mPrevTrans = *&sead::Vector3f::zero;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mMoveEffectTrans.x = sead::Vector3f::zero.x;
    mMoveEffectTrans.y = y2;
    mMoveEffectTrans.z = z2;
    mStateBlowDown = NULL;
    mIsBodyBlownDown = NULL;
}

void SamboHeadNrvLand::execute(al::NerveKeeper* a1)
{
    SamboHead* host = (SamboHead*)a1->mHost;
    if (al::isFirstStep(host)) {
        s32 landBodyIndex = host->mLandBodyIndex;
        if (landBodyIndex == -1) {
            copyMatrix(&host->mLandMtx, host->getBaseMtx());
        } else {
            SamboBody* bodies = host->mBodies[landBodyIndex];
            copyMatrix(&host->mLandMtx, bodies->getBaseMtx());
        }
    }
    if (!al::isActionEnd(host)) return;
    for (s32 i = 0; host->mBodyNum > i; i++) {
        if (!host->mBodies[i]->isBlowDownOrDead()) host->mBodies[i]->startMove(i, sSamboBodyMoveInterval);
    }
    al::tryStartAction(host, "Move");
    if (!al::isExistRail(host)) {
        al::setNerve(host, &sSamboHeadNrvStand);
        return;
    }
    al::setNerve(host, &sSamboHeadNrvMoveRail);
}

void SamboHeadNrvStand::execute(al::NerveKeeper* a1)
{

}

void SamboHeadNrvBlowDown::execute(al::NerveKeeper* a1)
{
    SamboHead* host = (SamboHead*)a1->mHost;
    if (al::isFirstStep(host)) {
        for (s32 i = 0; host->mBodyNum > i; i++) {
            host->mBodies[i]->blowDownByHead(i, host->mStateBlowDown->mMsg);
        }
    }
    if (!al::updateNerveState(host)) return;
    rp::appearCoinByBlowDown(host, host->mStateBlowDown);
    host->kill();
}

void SamboHeadNrvSwitchWait::execute(al::NerveKeeper* a1)
{

}
