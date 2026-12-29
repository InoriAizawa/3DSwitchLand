#include "MapObj/Trampoline.hpp"

#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TrampolineNrvReaction.hpp"
#include "Library/Nerve/TrampolineNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__NrvRailMoveMovement__RailMoveMovementNrvMove.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Rail/RailClippingInit.hpp"
#include "Library/Rail/RailMoveMovement.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D68CC[];

bool Trampoline::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (!al::isMsgPlayerFloorTouch(msg)) {
        if (!rp::isMsgBindStart(msg) || mFloorTouchTimer <= 0 || (!al::isNerve(this, &sTrampolineNrvWait) && (!al::isNerve(this, &sTrampolineNrvReaction) || !al::isGreaterStep(this, 5)))) {
            isReceived = rp::isMsgBindInit(msg);
            if (!isReceived) return isReceived;
            if (rp::isPlayerHipDrop(other)) mJumpInputTimer = 2;
            mPlayerPuppet = rp::startPlayerPuppet(self, other);
            al::invalidateClipping(this);
            al::RailMoveMovement* railMoveMovement = mRailMoveMovement;
            mFloorTouchTimer = 0;
            if (railMoveMovement) {
                mIsBounced = true;
                mRailWaitTimer = 0x28;
            }
            al::setNerve(this, &sTrampolineNrvReaction);
        }
    } else {
        if (al::isNerve(this, &sTrampolineNrvReaction) && al::isLessEqualStep(this, 5)) {
            isReceived = false;
            return isReceived;
        }
        mFloorTouchTimer = 3;
    }
    isReceived = true;
    return isReceived;
}

void Trampoline::init(const al::ActorInitInfo& info)
{
    s32 b14[2];
    al::initActor(this, info);
    al::initNerve(this, &sTrampolineNrvWait, 0);
    mJumpPower = 0x28;
    al::tryGetArg0(&mJumpPower, info);
    al::RailMoveMovement* railMoveMovement = al::tryCreateRailMoveMovement(this, info, "Arg1", "Arg2");
    mRailMoveMovement = railMoveMovement;
    if (railMoveMovement) {
        al::onDrawClipping(this);
        al::initRailClippingInfo(&mClippingCenter, this, 100.0f, al::getClippingRadius(this));
        al::RailMoveMovement* railMoveMovement2 = mRailMoveMovement;
        railMoveMovement2->appear();
        if (mRailMoveMovement) {
            rp::trySetShadowLengthByArg(this, info, 3, false);
            goto L33;
        }
    }
    rp::trySetShadowLengthByArg(this, info, 3, &mClippingCenter, false);
L33:;
    al::tryGetArg4(&mIsKeepHorizontalSpeed, info);
    field<s32>(b14, 0x0) = -1;
    al::tryGetArg7((s32*)b14, info);
    if (field<s32>(b14, 0x0) != -1) {
        al::RailMoveMovement* railMoveMovement3 = mRailMoveMovement;
        railMoveMovement3->kill();
    }
    makeActorAppeared();
}

void Trampoline::control()
{
    s32 inputTimer;
    al::RailMoveMovement* railMoveMovement = mRailMoveMovement;
    if (railMoveMovement) {
        if (railMoveMovement->mIsDead && mIsBounced) {
            s32 railWaitTimer = mRailWaitTimer - 1;
            mRailWaitTimer = railWaitTimer;
            if (railWaitTimer <= 0) railMoveMovement->appear();
        }
        al::RailMoveMovement* railMoveMovement2 = mRailMoveMovement;
        if (!railMoveMovement2->mIsDead) railMoveMovement2->update();
    }
    if (rp::isPadTriggerJump(0)) {
        inputTimer = 7;
    } else {
        s32 jumpInputTimer = mJumpInputTimer;
        if (jumpInputTimer <= 0) goto L1F;
        inputTimer = jumpInputTimer - 1;
    }
    mJumpInputTimer = inputTimer;
L1F:;
    s32 floorTouchTimer = mFloorTouchTimer;
    if (floorTouchTimer > 0) mFloorTouchTimer = floorTouchTimer - 1;
}

void TrampolineNrvReaction::execute(al::NerveKeeper* a1)
{
    ((Trampoline*)a1->mHost)->exeReaction();
}

Trampoline::Trampoline(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mRailMoveMovement = NULL;
    mPlayerPuppet = NULL;
    mFloorTouchTimer = 0;
    mJumpPower = 0x28;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mClippingCenter.z = sead::Vector3f::zero.z;
    mJumpInputTimer = 0;
    mRailWaitTimer = 0x28;
    mClippingCenter.x = x5;
    mClippingCenter.y = y;
    mIsBounced = false;
    mIsKeepHorizontalSpeed = false;
}

al::RailMoveMovement* al::tryCreateRailMoveMovement(al::LiveActor* actor, const al::ActorInitInfo& info, const char* speedKey, const char* moveTypeKey)
{
    void* movement = (void*)al::isExistRail(info);
    if (movement) {
        actor->initRailKeeper(info);
        al::setSyncRailToNearestPos(actor);
        movement = operator new(0x18);
        if (movement) {
            new (movement) al::NerveStateBase();
            field<s32>(movement, 0xC) = (s32)actor;
            field<s32>(movement, 0x0) = (s32)data_003D68CC;
            field<f32>(movement, 0x10) = 10.0f;
            field<s32>(movement, 0x14) = 0;
            void* newMovement = movement;
            al::tryGetArgF32((f32*)((u8*)movement + 0x10), *info.mPlacementInfo, speedKey);
            al::tryGetArgS32((s32*)((u8*)newMovement + 0x14), *info.mPlacementInfo, moveTypeKey);
            if ((u32)field<s32>(newMovement, 0x14) >= 3) field<s32>(newMovement, 0x14) = 0;
            ((al::NerveExecutor*)newMovement)->initNerve(&sRailMoveMovementNrvMove, 0);
            movement = newMovement;
        }
    }
    return (al::RailMoveMovement*)movement;
}

void TrampolineNrvWait::execute(al::NerveKeeper* a1)
{
    Trampoline* host = (Trampoline*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::validateClipping(host);
    al::tryStartAction(host, "Wait");
}
