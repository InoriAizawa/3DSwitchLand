#include "MapObj/DokanWorldWarp.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/DokanGuide.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/DokanWorldWarpNrvEnd.hpp"
#include "Library/Nerve/DokanWorldWarpNrvEnter.hpp"
#include "Library/Nerve/DokanWorldWarpNrvMoveToCenter.hpp"
#include "Library/Nerve/DokanWorldWarpNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

bool DokanWorldWarp::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isMsg54(msg)) {
        if (al::isMsgPlayerFloorTouch(msg)) {
            mFloorTouchTimer = 3;
        } else {
            if (mFloorTouchTimer > 0 && rp::isMsgBindStart(msg)) mGuideTimer = 1;
            if (mFloorTouchTimer <= 0 || !rp::isMsgBindStart(msg) || !rp::isPadHoldSquat(0) || !al::isNerve(this, &sDokanWorldWarpNrvWait)) {
                isReceived = rp::isMsgBindInit(msg);
                if (!isReceived) return isReceived;
                mPuppet = rp::startPlayerPuppet(self, other);
                rp::invalidateStageOperation();
                al::onDrawClipping(this);
                al::setNerve(this, &sDokanWorldWarpNrvMoveToCenter);
                mIsCaught = true;
            }
        }
    }
    isReceived = true;
    return isReceived;
}

void DokanWorldWarp::init(const al::ActorInitInfo& info)
{
    s32 isUseGuide[1];
    al::initActor(this, info);
    sead::Vector3f* trans = &al::getTrans(this);
    mDokanTrans.x = trans->x;
    mDokanTrans.y = trans->y;
    mDokanTrans.z = trans->z;
    field<u8>(isUseGuide, 0x0) = 0;
    al::tryGetArg7((bool*)isUseGuide, info);
    if (field<u8>(isUseGuide, 0x0) != 0) {
        mDokanGuide = new DokanGuide(*info.mLayoutInitInfo, &mDokanTrans);
    }
    al::initNerve(this, &sDokanWorldWarpNrvWait, 0);
    makeActorAppeared();
}

void DokanWorldWarp::control()
{
    s32 floorTouchTimer = mFloorTouchTimer;
    if (floorTouchTimer > 0) mFloorTouchTimer = floorTouchTimer - 1;
    s32 guideTimer = mGuideTimer;
    if (guideTimer > 0) mGuideTimer = guideTimer - 1;
}

void DokanWorldWarpNrvMoveToCenter::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    sead::Quatf quat;
    sead::Vector3f trans;
    f32 y;
    f32 z;
    DokanWorldWarp* host = (DokanWorldWarp*)a1->mHost;
    if (al::isFirstStep(host)) {
        DokanGuide* dokanGuide = host->mDokanGuide;
        if (dokanGuide) dokanGuide->tryEnd();
        rp::setPuppetVelocity(host->mPuppet, sead::Vector3f::zero);
        sead::Vector3f* puppetTrans = &rp::getPuppetTrans(host->mPuppet);
        host->mStartTrans.x = puppetTrans->x;
        host->mStartTrans.y = puppetTrans->y;
        host->mStartTrans.z = puppetTrans->z;
        rp::startPuppetAction(host->mPuppet, sead::SafeString("DokanReady"));
        rp::calcPuppetQuat(&host->mStartQuat, host->mPuppet);
        al::calcTransLocalOffsetY(&host->mEndTrans, host, 150.0f);
        sead::Quatf* quatf = &al::getQuat(host);
        f32 x33 = quatf->x;
        y = quatf->y;
        z = quatf->z;
        host->mEndQuat.w = quatf->w;
        host->mEndQuat.x = x33;
        host->mEndQuat.y = y;
        host->mEndQuat.z = z;
        up = sead::Vector3f::ey;
        al::calcUpDirByQuat(&up, host);
        al::calcQuatFaceToCamera(&host->mEndQuat, up);
    }
    al::lerpVec(&trans, host->mStartTrans, host->mEndTrans, al::calcNerveRate(host, 5));
    rp::setPuppetTrans(host->mPuppet, trans);
    al::slerpQuat(&quat, host->mStartQuat, host->mEndQuat, al::calcNerveRate(host, 5));
    rp::setPuppetQuat(host->mPuppet, quat);
    if (al::isGreaterStep(host, 5)) al::setNerve(host, &sDokanWorldWarpNrvEnter);
}

DokanWorldWarp::DokanWorldWarp(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mDokanGuide = NULL;
    mStartQuat = *&sead::Quatf::unit;
    mStartTrans = *&sead::Vector3f::zero;
    mEndTrans = *&sead::Vector3f::zero;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mDokanTrans.x = sead::Vector3f::zero.x;
    mDokanTrans.y = y;
    mDokanTrans.z = z;
    mFloorTouchTimer = 0;
    mGuideTimer = 0;
    mIsCaught = false;
}

bool DokanWorldWarp::isDemoEnd()
{
    return al::isNerve(this, &sDokanWorldWarpNrvEnd);
}

bool DokanWorldWarp::isCaught()
{
    return mIsCaught;
}

void DokanWorldWarpNrvEnter::execute(al::NerveKeeper* a1)
{
    DokanWorldWarp* host = (DokanWorldWarp*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::startPuppetAction(host->mPuppet, sead::SafeString("DokanIn"));
        rp::setPuppetTrans(host->mPuppet, host->mEndTrans);
        rp::hidePuppetSilhouette(host->mPuppet);
    }
    if (!rp::isPuppetActionEnd(host->mPuppet)) return;
    rp::hidePuppetModel(host->mPuppet);
    al::setNerve(host, &sDokanWorldWarpNrvEnd);
}

void DokanWorldWarpNrvEnd::execute(al::NerveKeeper* a1)
{

}

void DokanWorldWarpNrvWait::execute(al::NerveKeeper* a1)
{
    DokanWorldWarp* host = (DokanWorldWarp*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateDrawClipping(host);
        al::tryStartAction(host, "Wait");
    }
    DokanGuide* dokanGuide = host->mDokanGuide;
    if (host->mGuideTimer <= 0) {
        if (dokanGuide) dokanGuide->tryEnd();
    } else if (dokanGuide) {
        dokanGuide->tryAppear();
    }
}
