#include "MapObj/FrameOutChecker.hpp"

#include "Enemy/Garigari.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/FrameOutCheckerNrvCheck.hpp"
#include "Library/Nerve/FrameOutCheckerNrvEnd.hpp"
#include "Library/Nerve/FrameOutCheckerNrvStart.hpp"
#include "Library/Nerve/GarigariNrvSwitchWait.hpp"
#include "Library/Nerve/GarigariNrvWait.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Screen/TopScreenAspect.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/FrameOutCheckerFunctor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerWallActionCheck.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003BDAF4[];
extern u8 data_003BDAFC[];

void FrameOutChecker::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase2;
    al::FunctorBase functorBase;
    al::initExecutorMapObjMovement(this, info);
    al::initActorPoseTQSV(this);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::initNerve(this, &sFrameOutCheckerNrvStart, 0);
    if (al::isObjectName(info, "FrameOutCheckerLeftBottom")) {
        mIsCheckLeft = true;
        mIsCheckRight = false;
    } else {
        s32 v11 = al::isObjectName(info, "FrameOutCheckerLeftRightBottom");
        mIsCheckLeft = true;
        if (v11 == 0) {
            mIsCheckRight = false;
            mIsCheckBottom = false;
            goto L18;
        }
        mIsCheckRight = true;
    }
    mIsCheckBottom = true;
L18:;
    mFrustum = new al::ViewFrustum();
    copy<2>(&functorBase2.mFunction, (void*)data_003BDAFC);
    field<s32>(&functorBase2, 0x0) = (s32)data_003D5C0C;
    functorBase2.mObject = this;
    copy<2>(&functorBase.mFunction, (void*)data_003BDAF4);
    field<s32>(&functorBase, 0x0) = (s32)data_003D5C0C;
    functorBase.mObject = this;
    if (!al::listenStageSwitchOnOffAppear(&((al::IUseStageSwitch&)*this), functorBase, functorBase2)) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

void FrameOutChecker::kill()
{
    al::LiveActor::kill();
}

void FrameOutChecker::appear()
{
    al::LiveActor::appear();
    al::setNerve(this, &sFrameOutCheckerNrvStart);
}

FrameOutChecker::FrameOutChecker(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mFrustum = NULL;
    mFrameOutCount = 0;
    mIsCheckLeft = false;
    mIsCheckRight = false;
    mIsCheckBottom = false;
}

void Garigari::startByStageSwitch()
{
    if (!al::isNerve(this, &sGarigariNrvSwitchWait)) return;
    al::setNerve(this, &sGarigariNrvWait);
}

bool al::ViewFrustum::isInsideLeft(const sead::Vector3f& position, f32 radius)
{
    sead::Vector3f offset;
    offset.setSub(position, mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    return -(mTanX * (mFrontDir.x * offsetX + mFrontDir.y * offsetY + mFrontDir.z * offsetZ) + mSecantX * radius) > mSideDir.x * offsetX + mSideDir.y * offsetY + mSideDir.z * offsetZ ? 0 : 1;
}

bool al::ViewFrustum::isInsideRight(const sead::Vector3f& position, f32 radius)
{
    sead::Vector3f offset;
    offset.setSub(position, mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    return mTanX * (mFrontDir.x * offsetX + mFrontDir.y * offsetY + mFrontDir.z * offsetZ) + mSecantX * radius < mSideDir.x * offsetX + mSideDir.y * offsetY + mSideDir.z * offsetZ ? 0 : 1;
}

bool al::ViewFrustum::isInsideBottom(const sead::Vector3f& position, f32 radius)
{
    sead::Vector3f offset;
    offset.setSub(position, mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    return -(mTanY * (mFrontDir.x * offsetX + mFrontDir.y * offsetY + mFrontDir.z * offsetZ) + mSecantY * radius) > mUpDir.x * offsetX + mUpDir.y * offsetY + mUpDir.z * offsetZ ? 0 : 1;
}

void FrameOutCheckerNrvEnd::execute(al::NerveKeeper* a1)
{

}

void FrameOutCheckerNrvStart::execute(al::NerveKeeper* a1)
{
    FrameOutChecker* host = (FrameOutChecker*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0x1E)) return;
    al::setNerve(host, &sFrameOutCheckerNrvCheck);
}

void FrameOutCheckerNrvCheck::execute(al::NerveKeeper* a1)
{
    FrameOutChecker* host = (FrameOutChecker*)a1->mHost;
    f32 aspect = al::getTopScreenAspect();
    f32 fovyDegree = al::getSceneCameraFovyDegree();
    sead::Matrix34f* viewMtx = al::getSceneCameraViewMtxPtr();
    host->mFrustum->set(viewMtx, fovyDegree, aspect, 0.0f, 10000.0f);
    if ((host->mIsCheckLeft && !host->mFrustum->isInsideLeft(rp::getPlayerPos(), 100.0f)) || (host->mIsCheckRight && !host->mFrustum->isInsideRight(rp::getPlayerPos(), 100.0f)) || (host->mIsCheckBottom && !host->mFrustum->isInsideBottom(rp::getPlayerPos(), 100.0f))) {
        s32 v5 = host->mFrameOutCount + 1;
        host->mFrameOutCount = v5;
        if (v5 >= 0x1E) {
            rp::killPlayer();
            al::setNerve(host, &sFrameOutCheckerNrvEnd);
        }
    } else {
        host->mFrameOutCount = 0;
    }
}
