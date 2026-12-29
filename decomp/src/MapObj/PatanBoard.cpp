#include "MapObj/PatanBoardParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatanBoardNrvClose.hpp"
#include "Library/Nerve/PatanBoardNrvHide.hpp"
#include "Library/Nerve/PatanBoardNrvOpen.hpp"
#include "Library/Nerve/PatanBoardNrvOpenStart.hpp"
#include "Library/Nerve/PatanBoardNrvWait.hpp"
#include "Library/Nerve/PatanBoardStarterNrvOffWait.hpp"
#include "Library/Nerve/PatanBoardStarterNrvOnToOff.hpp"
#include "Library/Nerve/PatanBoardStarterNrvOnWait.hpp"
#include "Library/Nerve/PatanBoxNrvClose.hpp"
#include "Library/Nerve/PatanBoxNrvOpenWait.hpp"
#include "Library/Nerve/PatanBoxNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PatanBoard.hpp"
#include "MapObj/PatanBoardFunctor.hpp"
#include "MapObj/PatanBoardStarter.hpp"
#include "MapObj/PatanBox.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003BEBCC;
extern s32 data_003BEBD0;
extern s32 data_003BEBD4;
extern s32 data_003BEBD8;
extern bool sPatanBoardIsOpenPlus;
extern bool sPatanBoardIsClosePlus;

void PatanBoard::calcCloseRotate()
{
    if (!mNextBoard) {
        al::calcSideDirByQuat(&mCloseAxis, mInitQuat);
        mCloseAngle = sPatanBoardIsClosePlus ? 180.0f : -180.0f;
        return;
    }

    sead::Vector3f nextPivotTrans;
    al::rotateVecByQuat(&nextPivotTrans, mNextBoard->mInitQuat, mNextBoard->mOpenPivot);
    nextPivotTrans.setAdd(nextPivotTrans, mNextBoard->mInitTrans);
    sead::Vector3f toNextPivot;
    toNextPivot.setSub(nextPivotTrans, mInitTrans);

    // The pivot as this board sees it: turned by the inverse of its rotation.
    const sead::Quatf& quat = mInitQuat;
    sead::Quatf turned;
    turned.x = quat.z * toNextPivot.y - quat.y * toNextPivot.z + quat.w * toNextPivot.x;
    turned.y = quat.x * toNextPivot.z - quat.z * toNextPivot.x + quat.w * toNextPivot.y;
    turned.z = quat.y * toNextPivot.x - quat.x * toNextPivot.y + quat.w * toNextPivot.z;
    turned.w = quat.x * toNextPivot.x + quat.y * toNextPivot.y + quat.z * toNextPivot.z;
    mClosePivot.x = turned.x * quat.w + turned.y * quat.z - turned.z * quat.y + turned.w * quat.x;
    mClosePivot.y = turned.y * quat.w - turned.x * quat.z + turned.z * quat.x + turned.w * quat.y;
    mClosePivot.z = turned.x * quat.y - turned.y * quat.x + turned.z * quat.w + turned.w * quat.z;

    sead::Vector3f up;
    al::calcUpDirByQuat(&up, mInitQuat);
    al::normalize(&toNextPivot);
    crossProduct(&mCloseAxis, &up, &toNextPivot);
    al::normalize(&mCloseAxis);

    sead::Vector3f nextPivotToTrans;
    nextPivotToTrans.setSub(mNextBoard->mInitTrans, nextPivotTrans);
    f32 upward = nextPivotToTrans.x * up.x + nextPivotToTrans.y * up.y + nextPivotToTrans.z * up.z;
    f32 backward = -(nextPivotToTrans.x * toNextPivot.x + nextPivotToTrans.y * toNextPivot.y) - nextPivotToTrans.z * toNextPivot.z;
    mCloseAngle = atan2F(upward, backward) * 57.295776f;
    if (sPatanBoardIsClosePlus) {
        if (mCloseAngle < 0.0f) mCloseAngle += 360.0f;
    } else {
        if (mCloseAngle > 0.0f) mCloseAngle -= 360.0f;
    }
}

void PatanBoard::init(const al::ActorInitInfo& info)
{
    al::FunctorBase switchAFunctor;
    al::FunctorBase switchBFunctor;
    al::initActor(this, info);
    al::initNerve(this, &sPatanBoardNrvOpenStart, 0);
    sead::Quatf* quat = &al::getQuat(this);
    mInitQuat.x = quat->x;
    mInitQuat.y = quat->y;
    mInitQuat.z = quat->z;
    mInitQuat.w = quat->w;
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    al::calcSideDirByQuat(&mOpenAxis, mInitQuat);
    mOpenAxis.x = -mOpenAxis.x;
    mOpenAxis.y = -mOpenAxis.y;
    mOpenAxis.z = -mOpenAxis.z;
    if (al::calcLinkChildNum(info) > 0) {
        void* newBoard = operator new(0xC4);
        void* p2 = newBoard;
        if (p2) {
            new (p2) PatanBoard(mActorName);
            newBoard = p2;
        }
        mNextBoard = (PatanBoard*)newBoard;
        al::initLinksActor((al::LiveActor*)newBoard, info, 0);
        PatanBoard* nextBoard = mNextBoard;
        nextBoard->makeActorDead();
        mNextBoard->mPrevBoard = this;
    }
    if (al::isObjectName(info, "PatanBoardSmall")) {
        mOpenPivot.x = 0.0f;
        mOpenPivot.y = 0.0f;
        mOpenPivot.z = -100.0f;
        mClosePivot.x = 0.0f;
        mClosePivot.y = 0.0f;
        mClosePivot.z = 100.0f;
    }
    mWaitStep = 0xFA;
    al::tryGetArg0(&mWaitStep, info);
    mRotateStep = 0xA;
    al::tryGetArg1(&mRotateStep, info);
    al::onDrawClipping(this);
    s32 v20 = data_003BEBCC;
    s32 v21 = data_003BEBD0;
    switchBFunctor.mObject = this;
    field<s32>(&switchBFunctor, 0x0) = (s32)data_003D5A7C;
    switchBFunctor.mFunction = v20;
    switchBFunctor.mFunctionAdjustment = v21;
    al::listenStageSwitchOnB(&((al::IUseStageSwitch&)*this), switchBFunctor);
    s32 v24 = data_003BEBD4;
    s32 v25 = data_003BEBD8;
    switchAFunctor.mObject = this;
    field<s32>(&switchAFunctor, 0x0) = (s32)data_003D5A7C;
    switchAFunctor.mFunction = v24;
    switchAFunctor.mFunctionAdjustment = v25;
    if (!al::listenStageSwitchOnA(&((al::IUseStageSwitch&)*this), switchAFunctor)) {
        makeActorAppeared();
        return;
    }
    updatePose(mOpenAxis, mOpenPivot, mOpenAngle);
    al::setNerve(this, &sPatanBoardNrvHide);
    makeActorDead();
}

void PatanBoard::appearFrom(const sead::Vector3f& prevTrans)
{
    sead::Vector3f up;
    sead::Vector3f toPrevTrans;
    sead::Vector3f front;
    sead::Vector3f pivotTrans;
    al::rotateVecByQuat(&pivotTrans, mInitQuat, mOpenPivot);
    pivotTrans.setAdd(pivotTrans, mInitTrans);
    toPrevTrans.setSub(prevTrans, pivotTrans);
    al::calcFrontDirByQuat(&front, mInitQuat);
    al::calcUpDirByQuat(&up, mInitQuat);
    f32 x21 = toPrevTrans.x;
    f32 y = toPrevTrans.y;
    f32 z = toPrevTrans.z;
    f32 openAngle = atan2F(x21 * up.x + y * up.y + z * up.z, x21 * front.x + y * front.y + z * front.z) * 57.295776f;
    mOpenAngle = openAngle;
    if (!sPatanBoardIsOpenPlus) {
        if (!(openAngle > 0.0f)) goto L34;
        openAngle -= 360.0f;
    } else {
        if (!(openAngle < 0.0f)) goto L34;
        openAngle += 360.0f;
    }
    mOpenAngle = openAngle;
L34:;
    updatePose(mOpenAxis, mOpenPivot, openAngle);
    al::setNerve(this, &sPatanBoardNrvOpenStart);
    appear();
    al::invalidateCollisionParts(this);
}

PatanBoard::PatanBoard(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mInitQuat = *&sead::Quatf::unit;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mInitTrans.z = sead::Vector3f::zero.z;
    mInitTrans.x = x5;
    mInitTrans.y = y;
    mOpenAxis.x = 1.0f;
    mOpenAxis.y = 0.0f;
    mOpenAxis.z = 0.0f;
    mOpenPivot.x = 0.0f;
    mOpenPivot.y = 0.0f;
    mOpenPivot.z = -125.0f;
    mCloseAxis.x = 1.0f;
    mCloseAxis.y = 0.0f;
    mCloseAxis.z = 0.0f;
    mClosePivot.x = 0.0f;
    mClosePivot.y = 0.0f;
    mClosePivot.z = 125.0f;
    mOpenAngle = 180.0f;
    mCloseAngle = 180.0f;
    mPrevBoard = NULL;
    mRotateStep = 0xA;
    mWaitStep = 0xFA;
    mNextBoard = NULL;
}

void PatanBoardStarter::offBySwitch()
{
    if (!al::isNerve(this, &sPatanBoardStarterNrvOnWait)) return;
    al::invalidateClipping(this);
    al::setNerve(this, &sPatanBoardStarterNrvOnToOff);
}

void PatanBoard::updatePose(const sead::Vector3f& axis, const sead::Vector3f& pivot, f32 degree)
{
    sead::Vector3f pivotTrans;
    sead::Vector3f trans;
    sead::Vector3f rotatedPivot;
    sead::Vector3f vector;
    al::rotateQuatRadian(al::getQuatPtr(this), mInitQuat, axis, degree * 0.017453292f);
    al::rotateVecByQuat(&pivotTrans, mInitQuat, pivot);
    pivotTrans.setAdd(pivotTrans, mInitTrans);
    al::rotateVecByQuat(&rotatedPivot, al::getQuat(this), pivot);
    vector.setSub(pivotTrans, rotatedPivot);
    trans = vector;
    al::setTrans(this, trans);
}

bool al::listenStageSwitchOnB(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* listener;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734()) {
        listener = new al::StageSwitchListener();
        (listener)->setOnFunctor(onSwitchOn);
        al::LiveActorKit* liveActorKit = al::getLiveActorKit();
        liveActorKit->mStageSwitchDirector->registerListener(listener, stageSwitchAccesser);
        return true;
    }
    return false;
}

void PatanBoard::offStartSwitch()
{
    PatanBoard* self = this;
    for (;;) {
        PatanBoard* prevBoard = self->mPrevBoard;
        if (!prevBoard) break;
        self = prevBoard;
    }
    al::tryOffStageSwitchA(&((al::IUseStageSwitch&)*self));
}

void al::tryOffStageSwitchA(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734() && stageSwitchAccesser->isOnSwitch()) stageSwitchAccesser->offSwitch();
}

void PatanBox::closeBySwitch()
{
    if (!al::isNerve(this, &sPatanBoxNrvOpenWait)) return;
    al::invalidateClipping(this);
    al::setNerve(this, &sPatanBoxNrvClose);
}

void PatanBoxNrvClose::execute(al::NerveKeeper* a1)
{
    PatanBox* host = (PatanBox*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Close");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPatanBoxNrvWait);
}

void PatanBoxNrvOpenWait::execute(al::NerveKeeper* a1)
{
    PatanBox* host = (PatanBox*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
}

void PatanBoardNrvOpenStart::execute(al::NerveKeeper* a1)
{
    PatanBoard* host = (PatanBoard*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateCollisionParts(host);
        if (host->mFlags.mIsHideModel) al::showModel(host);
        al::tryStartAction(host, "OpenStart");
    }
    f32 rotateRate = al::calcNerveRate(host, host->mRotateStep);
    host->updatePose(host->mOpenAxis, host->mOpenPivot, (1.0f - rotateRate) * host->mOpenAngle);
    if (al::isStep(host, 5)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjPatanPanelOpenStart");
    if (!al::isGreaterEqualStep(host, host->mRotateStep)) return;
    al::validateCollisionParts(host);
    al::setNerve(host, &sPatanBoardNrvOpen);
}

void PatanBoardNrvWait::execute(al::NerveKeeper* a1)
{
    PatanBoard* host = (PatanBoard*)a1->mHost;
    if (al::isStep(host, host->mWaitStep - 0x19)) al::tryStartAction(host, "CloseSign");
    if (!al::isGreaterEqualStep(host, host->mWaitStep)) return;
    host->calcCloseRotate();
    al::setNerve(host, &sPatanBoardNrvClose);
}

void PatanBoardNrvClose::execute(al::NerveKeeper* a1)
{
    PatanBoard* host = (PatanBoard*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Close");
        al::invalidateCollisionParts(host);
    }
    if (host->mNextBoard) {
        f32 rotateRate = al::calcNerveRate(host, host->mRotateStep);
        host->updatePose(host->mCloseAxis, host->mClosePivot, rotateRate * host->mCloseAngle);
    }
    if (al::isStep(host, host->mRotateStep)) al::hideModel(host);
    if (!al::isGreaterEqualStep(host, host->mRotateStep + 5)) return;
    al::setNerve(host, &sPatanBoardNrvHide);
    if (!host->mNextBoard) {
        PatanBoard* prevBoard = host->mPrevBoard;
        if (!prevBoard) {
            al::tryOffStageSwitchA(&((al::IUseStageSwitch&)*host));
        } else {
            prevBoard->offStartSwitch();
        }
    }
    host->kill();
}

void PatanBoardNrvHide::execute(al::NerveKeeper* a1)
{

}

void PatanBoardNrvOpen::execute(al::NerveKeeper* a1)
{
    PatanBoard* host = (PatanBoard*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Open");
    if (!al::isGreaterEqualStep(host, 5)) return;
    PatanBoard* nextBoard = host->mNextBoard;
    if (nextBoard) {
        copy<2>(&nextBoard->mWaitStep, &host->mWaitStep);
        sead::Vector3f* trans = &al::getTrans(host);
        host->mNextBoard->appearFrom(*trans);
    }
    al::setNerve(host, &sPatanBoardNrvWait);
}

void PatanBoardStarterNrvOnToOff::execute(al::NerveKeeper* a1)
{
    PatanBoardStarter* host = (PatanBoardStarter*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "OnToOff");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPatanBoardStarterNrvOffWait);
}
