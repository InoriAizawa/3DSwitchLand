#include "MapObj/Dokan.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/GessoUpdateVelocity.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Layout/DokanGuide.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutPaneGroup.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/DokanNrvAppear.hpp"
#include "Library/Nerve/DokanNrvDisappear.hpp"
#include "Library/Nerve/DokanNrvIn.hpp"
#include "Library/Nerve/DokanNrvMoveToExit.hpp"
#include "Library/Nerve/DokanNrvOut.hpp"
#include "Library/Nerve/DokanNrvReady.hpp"
#include "Library/Nerve/DokanNrvWait.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/DokanSwitchBType.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

extern u8 data_003D226C[];
extern u8 data_003D22D4[];
extern u8 data_003D22E0[];
extern u8 data_003D22F4[];

bool Dokan::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f front;
    sead::Vector3f playerFront;
    bool result;
    if (!al::isMsg54(msg)) {
        if (!al::isMsgPlayerFloorTouch(msg)) {
            if (!al::isMsgPlayerWallTouch(msg)) {
                if (rp::isMsgBindStart(msg) && mTouchTimer > 0 && mExitDokan && (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this)) || al::isOnStageSwitchA(&((al::IUseStageSwitch&)*this)))) mGuideTimer = 1;
                if (rp::isMsgBindStart(msg) && mTouchTimer > 0 && mExitDokan && (!al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this)) || al::isOnStageSwitchA(&((al::IUseStageSwitch&)*this)))) {
                    if (!mIsSide) {
                        result = rp::isPadHoldSquat(0);
                        if (!result) return result;
                    }
                    if (al::isNerve(this, &sDokanNrvWait)) goto LAB;
                }
                if (rp::isMsgBindInit(msg)) {
                    mPuppet = rp::startPlayerPuppet(self, other);
                    rp::invalidateStageOperation();
                    al::onDrawClipping(this);
                    al::setNerve(this, &sDokanNrvReady);
                    goto LAB;
                }
                result = rp::isMsgBindCancel(msg);
                if (!result) return result;
                Dokan* exitDokan = mExitDokan;
                exitDokan->mIsPlayerComingOut = false;
                exitDokan->mTouchTimer = 0;
                if (exitDokan->mIsOutOnly && !exitDokan->mFlags.mIsDead) {
                    al::setNerve(exitDokan, &sDokanNrvDisappear);
                    al::onDrawClipping(exitDokan);
                }
                al::CameraTicket* exitCamera = mExitDokan->mExitCamera;
                if (exitCamera) al::endCamera(exitCamera);
                al::setNerve(this, &sDokanNrvWait);
                mTouchTimer = 0;
                goto LAB;
            }
            if (!mIsSide || mIsPlayerComingOut) goto LAB;
            rp::calcPlayerFrontDir(&playerFront);
            al::calcFrontDir(&front, this);
            if (!(playerFront.x * front.x + playerFront.y * front.y + playerFront.z * front.z < 0.0f)) goto LAB;
        } else if (mIsSide || mIsPlayerComingOut) {
            goto LAB;
        }
        mTouchTimer = 3;
    } else {
        if (mIsSide) {
            result = false;
            return result;
        }
        if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) return al::isOnStageSwitchA(&((al::IUseStageSwitch&)*this));
    }
LAB:;
    result = true;
    return result;
}

void Dokan::init(const al::ActorInitInfo& info)
{
    s32 b50[4];
    s32 string[2];
    s32 isGuide[2];
    s32 y;
    bool isSynced;
    f32 x;
    bool isSideName = al::isObjectName(info, "DokanSide");
    if (!isSideName && !al::isObjectName(info, "DokanSideOutOnly")) {
        mIsSide = false;
    } else {
        mIsSide = true;
    }
    bool isOutOnlyName = al::isObjectName(info, "DokanOutOnly");
    if (!isOutOnlyName && !al::isObjectName(info, "DokanSideOutOnly")) {
        mIsOutOnly = false;
    } else {
        mIsOutOnly = true;
    }
    s32 archiveName = (s32)(mIsSide ? (void*)"DokanSide" : (void*)"Dokan");
    field<s32>(b50, 0x8) = (s32)data_003D9C3C;
    al::initActorWithArchiveName(this, info, (const char*)archiveName, NULL);
    sead::Vector3f* trans = &al::getTrans(this);
    mDokanTrans.x = trans->x;
    mDokanTrans.y = trans->y;
    mDokanTrans.z = trans->z;
    mIsInWater = al::isInWater(mDokanTrans);
    al::tryGetArg6((s32*)&mSwitchBType, info);
    field<u8>(isGuide, 0x0) = 0;
    al::tryGetArg7((bool*)isGuide, info);
    if (field<u8>(isGuide, 0x0) != 0 && !mIsSide) {
        mDokanGuide = new DokanGuide(*info.mLayoutInitInfo, &mDokanTrans);
    }
    mExitCamera = al::initObjectCamera(this, info, "\217\157\214\373\203\112\203\201\203\211" /* 出口カメラ */);
    Dokan* lastDokan = this;
    s32 linkNum = al::calcLinkChildNum(info);
    s32 i = 0;
    if (linkNum > 0) {
        field<s32>(b50, 0xC) = (s32)data_003D22D4;
        do {
            al::getLinksActorObjectName(info, i);
            void* newDokan = operator new(0xC4);
            if (newDokan) {
                field<s32>(((sead::SafeString*)string), 0x0) = field<s32>(b50, 0x8);
                ((sead::SafeString*)string)->mStringTop = "Dokan";
                new (newDokan) al::MapObjActor((*(sead::SafeString*)string));
                field<s32>(newDokan, 0x0) = (s32)data_003D226C;
                field<s32>(newDokan, 0x4) = field<s32>(b50, 0xC);
                field<s32>(newDokan, 0x60) = 0;
                field<s32>(newDokan, 0x64) = 0;
                field<s32>(newDokan, 0x68) = 0;
                field<s32>(newDokan, 0x6C) = 0;
                field<s32>(newDokan, 0x8) = (s32)data_003D22E0;
                field<s32>(newDokan, 0xC) = (s32)data_003D22F4;
                f32 x25 = flt((s32)data_00430504);
                f32 x26 = data_00430508;
                f32 x27 = flt((s32)data_0043050C);
                field<f32>(newDokan, 0x70) = sead::Quatf::unit.x;
                field<f32>(newDokan, 0x74) = x25;
                field<f32>(newDokan, 0x78) = x26;
                field<f32>(newDokan, 0x7C) = x27;
                copy<3>((u8*)newDokan + 0x90, (void*)&sead::Vector3f::zero);
                s32 x28 = bits(sead::Vector3f::zero.x);
                y = bits(sead::Vector3f::zero.y);
                field<s32>(newDokan, 0xA4) = bits(sead::Vector3f::zero.z);
                field<s32>(newDokan, 0xB4) = 0;
                field<s32>(newDokan, 0x9C) = x28;
                field<s32>(newDokan, 0xA0) = y;
                field<u8>(newDokan, 0xB8) = 0;
                field<u8>(newDokan, 0xB9) = 0;
                field<u8>(newDokan, 0xBA) = 0;
                field<u8>(newDokan, 0xBB) = 0;
                field<s32>(newDokan, 0xBC) = 0;
                field<s32>(newDokan, 0xC0) = 0;
            }
            al::initLinksActor((al::LiveActor*)newDokan, info, i);
            i++;
            lastDokan->mExitDokan = (Dokan*)newDokan;
            lastDokan = (Dokan*)newDokan;
        } while (i < linkNum);
    }
    lastDokan->mExitDokan = this;
    al::initNerve(this, &sDokanNrvWait, 0);
    if (linkNum > 0) {
        if (!mIsOutOnly) goto LB7;
        Dokan* exitDokan = mExitDokan;
        if (exitDokan == this) goto LAB;
        while (exitDokan->mIsOutOnly) {
            exitDokan = exitDokan->mExitDokan;
            if (exitDokan == this) break;
        }
    }
    if (mIsOutOnly) goto LAB;
LB7:;
    isSynced = al::trySyncStageSwitchAppear(this);
    if (!isSynced) return;
    al::setNerve(this, &sDokanNrvAppear);
    al::onDrawClipping(this);
    return;
LAB:;
    al::setNerve(this, &sDokanNrvAppear);
    al::onDrawClipping(this);
    makeActorDead();
}

void DokanNrvOut::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocitySum;
    sead::Vector3f actionName2;
    sead::Vector3f frontVelocity;
    sead::Vector3f vector;
    sead::Vector3f velocity;
    sead::Vector3f front;
    sead::Vector3f upVelocity;
    f32 frontSpeed;
    f32 upSpeed;
    Dokan* host = (Dokan*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) {
        rp::showPuppetModel(host->mPuppet);
        rp::startPuppetAction(host->mPuppet, sead::SafeString(host->mExitDokan->mIsSide ? "DokanSideOut" : "DokanOut"));
    }
    bool isEnd = rp::isPuppetActionEnd(host->mPuppet);
    if (isEnd) {
        rp::restartCounterTimeLimit();
        rp::validatePuppetItemGet(host->mPuppet);
        if (!host->mExitDokan->mIsSide) {
            rp::startPuppetAction(host->mPuppet, sead::SafeString("DokanJump"));
            al::calcFrontDirByQuat(&front, host->mExitDokan);
            if (host->mExitDokan->mIsInWater) {
                frontSpeed = 3.0f;
                upSpeed = 14.0f;
            } else {
                frontSpeed = 9.0f;
                upSpeed = 32.0f;
            }
            upVelocity.setMul(sead::Vector3f::ey, upSpeed);
            vector = upVelocity;
            frontVelocity.setMul(front, frontSpeed);
            actionName2 = frontVelocity;
            velocitySum.setAdd(vector, actionName2);
            velocity = velocitySum;
            rp::setPuppetVelocity(host->mPuppet, velocity);
            rp::endPuppetAndNull(&host->mPuppet, &sDokanBindEndParam);
        } else {
            rp::endBindAndPuppetNull(&host->mPuppet);
        }
        DokanSwitchBType switchBType = host->mSwitchBType;
        if (switchBType == cDokanSwitchBType_OnUntilOut) {
            al::tryOffStageSwitchB(&((al::IUseStageSwitch&)*host));
        } else if (switchBType == cDokanSwitchBType_OffUntilOut) {
            al::tryOnStageSwitchB(&((al::IUseStageSwitch&)*host));
        }
        rp::validateSceneInput();
        Dokan* exitDokan = host->mExitDokan;
        exitDokan->mIsPlayerComingOut = false;
        exitDokan->mTouchTimer = 0;
        if (exitDokan->mIsOutOnly && !exitDokan->mFlags.mIsDead) {
            al::setNerve(exitDokan, &sDokanNrvDisappear);
            al::onDrawClipping(exitDokan);
        }
        al::CameraTicket* exitCamera = host->mExitDokan->mExitCamera;
        if (exitCamera) al::endCamera(exitCamera);
        al::setNerve(host, &sDokanNrvWait);
        host->mTouchTimer = 0;
    }
}

void Dokan::control()
{
    s32 touchTimer = mTouchTimer;
    if (touchTimer > 0) mTouchTimer = touchTimer - 1;
    s32 guideTimer = mGuideTimer;
    if (guideTimer > 0) mGuideTimer = guideTimer - 1;
}

void DokanNrvReady::execute(al::NerveKeeper* a1)
{
    ((Dokan*)a1->mHost)->exeReady();
}

void DokanNrvMoveToExit::execute(al::NerveKeeper* a1)
{
    ((Dokan*)a1->mHost)->exeMoveToExit();
}

Dokan::Dokan(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 y;
    f32 z;
    mPuppet = NULL;
    mExitDokan = NULL;
    mExitCamera = NULL;
    mDokanGuide = NULL;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mStartQuat.x = sead::Quatf::unit.x;
    mStartQuat.y = x5;
    mStartQuat.z = x6;
    mStartQuat.w = x7;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y;
    mStartTrans.z = z;
    f32 x8 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mTouchTimer = 0;
    mEndTrans.z = z2;
    mEndTrans.x = x8;
    mEndTrans.y = y2;
    mIsSide = false;
    mIsOutOnly = false;
    mIsPlayerComingOut = false;
    mIsInWater = false;
    mGuideTimer = 0;
    mSwitchBType = cDokanSwitchBType_On;
}

void DokanNrvIn::execute(al::NerveKeeper* a1)
{
    Dokan* host = (Dokan*)a1->mHost;
    bool isFirst = al::isFirstStep(host);
    if (isFirst) {
        rp::startPuppetAction(host->mPuppet, sead::SafeString(host->mIsSide ? "DokanSideIn" : "DokanIn"));
        rp::setPuppetTrans(host->mPuppet, host->mEndTrans);
    }
    bool isEnd = rp::isPuppetActionEnd(host->mPuppet);
    if (!isEnd) return;
    rp::hidePuppetModel(host->mPuppet);
    al::setNerve(host, &sDokanNrvMoveToExit);
    al::stopScene(3);
}

void DokanNrvDisappear::execute(al::NerveKeeper* a1)
{
    Dokan* host = (Dokan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "DisAppear");
    if (!al::isActionEnd(host)) return;
    host->kill();
}

void DokanNrvAppear::execute(al::NerveKeeper* a1)
{
    Dokan* host = (Dokan*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Appear");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sDokanNrvWait);
}

void DokanNrvWait::execute(al::NerveKeeper* a1)
{
    Dokan* host = (Dokan*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::invalidateDrawClipping(host);
        al::tryStartAction(host, "Wait");
    }
    if (!host->mIsPlayerComingOut) {
        DokanGuide* dokanGuide = host->mDokanGuide;
        if (host->mGuideTimer <= 0) {
            if (dokanGuide) dokanGuide->tryEnd();
        } else if (dokanGuide) {
            dokanGuide->tryAppear();
        }
    }
}
