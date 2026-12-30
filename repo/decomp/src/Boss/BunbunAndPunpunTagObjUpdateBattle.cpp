#include "Boss/BunbunAndPunpunTagObjUpdateBattle.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunAndPunpunTagObj.hpp"
#include "Boss/BunbunStateBattle.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/Punpun.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Input/PadHoldLeft.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/CounterCoin.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Audio/BgmMiniGameStop.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorSensingArea.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvBattle.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvBattleBunbun.hpp"
#include "Library/Nerve/BunbunAndPunpunTagObjNrvBattlePunpun.hpp"
#include "Library/Nerve/CounterCoinNrvFlash.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/SceneUtil.hpp"
#include "Sound/BgmStartByName.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void BunbunAndPunpunTagObj::updateBattle()
{
    if (!mIsBgmStopped && mBunbun->isLifeZero() && mPunpun->mLife <= 0) {
        if (!mBunbun->isUseMiniGameBgm()) {
            rp::stopBgm(5);
        } else {
            rp::pauseMiniGameBgm(5);
        }
        mIsBgmStopped = true;
    }
    if (al::isNerve(this, &sBunbunAndPunpunTagObjNrvBattle) && !mPunpun->mFlags.mIsDead && mBunbun->mFlags.mIsDead) {
        mPunpun->notifyPartnerDead();
        al::setNerve(this, &sBunbunAndPunpunTagObjNrvBattlePunpun);
        return;
    }
    if (al::isNerve(this, &sBunbunAndPunpunTagObjNrvBattle) && mPunpun->mFlags.mIsDead && !mBunbun->mFlags.mIsDead) {
        mBunbun->notifyPartnerDead();
        if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*this)) && !al::isOnStageSwitchB(&((al::IUseStageSwitch&)*this))) al::onStageSwitchB(&((al::IUseStageSwitch&)*this));
        al::setNerve(this, &sBunbunAndPunpunTagObjNrvBattleBunbun);
        return;
    }
    if (!mBunbun->mFlags.mIsDead || !mPunpun->mFlags.mIsDead) return;
    if (!mBunbun->isUseMiniGameBgm()) {
        rp::startBgm("AfterBattle");
    } else {
        al::stopMiniGameBgm(0);
    }
    kill();
}

// The player stands still and no button is pressed: the coin counter comes up then.
bool rp::isPlayerIdle()
{
    bool isAnyInput;
    s32 isIdle;
    al::LiveActor* playerActor = getPlayerActor();
    s32 v = field<s32>(playerActor, 0x98);
    if (vcall<s32>(v, 0xC) != 0) {
        isIdle = 0;
    } else {
        al::LiveActor* playerActor2 = getPlayerActor();
        s32 v4 = field<s32>(playerActor2, 0x98);
        isIdle = vcall<s32>(v4, 0x0);
        if (isIdle != 0) {
            if (al::isNearZero(al::getPadLeftStick(0), 0.001f) && !al::isPadHoldA(0) && !al::isPadHoldB(0) && !al::isPadHoldX(0) && !al::isPadHoldY(0) && !al::isPadHoldL(0) && !al::isPadHoldR(0) && !al::isPadHoldUp(0) && !al::isPadHoldDown(0) && !al::isPadHoldLeft(0)) {
                isAnyInput = al::isPadHoldRight(0);
                if (!isAnyInput) goto L3F;
            }
            isAnyInput = true;
        L3F:;
            isIdle = isAnyInput ^ 1;
        }
    }
    return isIdle;
}

bool CounterCoin::isFlash()
{
    return al::isNerve((al::LiveActor*)this, &sCounterCoinNrvFlash);
}

// Moves the player toward the course and returns how far it still is.
f32 CourseSelectPlayer::updateRun()
{
    s32 b68[21];
    sead::Vector3f* nextTrans;
    if (al::isFirstStep((al::IUseNerve*)this) && mRunStep == 0) al::tryStartAction(mActor, "RunCourseSelect");
    ((sead::Vector3f*)((s32)b68 + 16))->setSub(mTargetTrans, al::getTrans(mActor));
    f32 x13 = field<f32>(b68, 0x10);
    f32 x14 = field<f32>(b68, 0x14);
    f32 x15 = field<f32>(b68, 0x18);
    field<f32>(b68, 0x0) = x13;
    field<f32>(b68, 0x4) = x14;
    field<f32>(b68, 0x8) = x15;
    f32 distance = __builtin_sqrtf(x13 * x13 + x14 * x14 + x15 * x15);
    al::normalizeOrZero((sead::Vector3f*)b68);
    f32 animSpeed = 40.0f;
    f32 runSpeed = animSpeed;
    al::LiveActor* actor = mActor;
    if (mIsRunOn) {
        animSpeed = 44.0f;
        runSpeed = 52.0f;
    }
    al::setSklAnimFrameRate(actor, 0, animSpeed * 0.071428575f);
    field<f32>(b68, 0x24) = 0.0f;
    field<f32>(b68, 0x28) = 0.0f;
    field<f32>(b68, 0x2C) = 0.1f;
    ((sead::Vector3f*)((s32)b68 + 0x14))->setAdd(*(sead::Vector3f*)b68, *(sead::Vector3f*)((s32)b68 + 0x24));
    copy<3>((void*)((s32)b68 + 0x30), (void*)((s32)b68 + 0x14));
    rp::turnToDirDegree(mActor, *(sead::Vector3f*)((s32)b68 + 0x30), 30.0f);
    al::LiveActor* actor2 = mActor;
    if (distance < runSpeed) {
        nextTrans = &mTargetTrans;
    } else {
        sead::Vector3f* trans = &al::getTrans(actor2);
        ((sead::Vector3f*)((s32)b68 + 0x48))->setMul(*(sead::Vector3f*)b68, runSpeed);
        copy<3>((void*)((s32)b68 + 0x14), (void*)((s32)b68 + 0x48));
        ((sead::Vector3f*)((s32)b68 + 0x48))->setAdd(*trans, *(sead::Vector3f*)((s32)b68 + 0x14));
        copy<3>((void*)((s32)b68 + 0x3C), (void*)((s32)b68 + 0x48));
        nextTrans = (sead::Vector3f*)((s32)b68 + 0x3C);
        actor2 = mActor;
    }
    al::setTrans(actor2, *nextTrans);
    mRunStep++;
    return distance;
}
