#include "Npc/Kinopio.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemType.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/KinopioNrvJoy.hpp"
#include "Library/Nerve/KinopioNrvRailMove.hpp"
#include "Library/Nerve/KinopioNrvRailTurn.hpp"
#include "Library/Nerve/KinopioNrvReaction.hpp"
#include "Library/Nerve/KinopioNrvScare.hpp"
#include "Library/Nerve/KinopioNrvSpin.hpp"
#include "Library/Nerve/KinopioNrvTakeOut.hpp"
#include "Library/Nerve/KinopioNrvTrampled.hpp"
#include "Library/Nerve/KinopioNrvTurn.hpp"
#include "Library/Nerve/KinopioNrvWait.hpp"
#include "Library/Nerve/LuigiNrvHelp.hpp"
#include "Library/Nerve/LuigiNrvWaitSwitch.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/RailRiderIsReachedGoal.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "Library/Thread/InitializeThread.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Npc/KinopioTelescope.hpp"
#include "Npc/Luigi.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::startItemAppearSe(al::IUseAudioKeeper* user, ItemType itemType, s32 kind)
{
    s32 seName;
    switch (itemType) {
    case cItemType_OneUp: case cItemType_KinokoSuper: case cItemType_KinokoSuperFast: case cItemType_FireFlower: case cItemType_SuperLeaf: case cItemType_BoomerangFlower: case cItemType_SuperStar: case cItemType_PatapataWing: case cItemType_AssistItem:
        seName = (s32)(kind == 1 ? (void*)"SeSyItemAppear" : (void*)"SeSyItemAppearLight");
        break;
    case cItemType_Poison: case cItemType_PoisonFast:
        seName = (s32)"SeSyKinokoPoisonAppear";
        break;
    case cItemType_Propeller:
        seName = (s32)"SeSyPropellerBlockAppear";
        break;
    case cItemType_None: case cItemType_Coin: case cItemType_Coin10: case cItemType_CoinRandom10: case cItemType_CoinInfinity: case cItemType_PopCoin: case cItemType_PopCoin3: case cItemType_PopCoin5: case cItemType_PopCoin5High: case cItemType_PopCoin10: case cItemType_PopCoinRandom5: case cItemType_OneUpFast: case cItemType_FireFlowerForce: case cItemType_SuperLeafForce: case cItemType_SuperLeafNormal: case cItemType_SuperLeafSpecial: case cItemType_BoomerangFlowerForce: default:
        seName = 0;
        break;
    }
    if (seName != 0) al::startSeByName(user, (const char*)seName);
}

void Luigi::onSwitchOffA()
{
    al::setNerve(this, &sLuigiNrvWaitSwitch);
    al::validateClipping(this);
}

void Luigi::onSwitchOnA()
{
    al::invalidateClipping(this);
}

bool Kinopio::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if ((!al::isNerve(this, &sKinopioNrvTrampled) || !al::isLessStep(this, 0xA)) && (!al::isNerve(this, &sKinopioNrvReaction) || !al::isLessStep(this, 0xA)) && (!al::isNerve(this, &sKinopioNrvSpin) || !al::isLessStep(this, 0xA))) {
        if (al::isMsgPlayerTrample(msg) || rp::isMsgPlayerHipDropAll(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::setNerve(this, &sKinopioNrvTrampled);
            return true;
        }
        if (al::isMsgPlayerTailAttack(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::setNerve(this, &sKinopioNrvSpin);
            return true;
        }
        if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg)) {
            if (rp::isMsgRollingAttack15(msg)) {
                sead::Vector3f* playerPos = &rp::getPlayerTrans();
                f32 y = playerPos->y;
                sead::Vector3f* actorTrans = &al::getTrans(this);
                if (actorTrans->y + 50.0f > y) goto L6B;
            }
            isReceived = al::isMsgKickKouraBreak(msg);
            if (!isReceived) return isReceived;
        }
    L6B:;
        if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) rp::startHitReactionAttackerByMsg(msg, self, other);
        if (rp::isMsgRollingAttack15(msg)) al::sendMsg42(other, self);
        al::setNerve(this, &sKinopioNrvReaction);
        return true;
    }
    isReceived = false;
    return isReceived;
}

void Kinopio::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if ((!al::isNerve(this, &sKinopioNrvTrampled) || !al::isLessStep(this, 0xA)) && al::isSensorName(self, "Body")) {
        sead::Vector3f* playerPos = &rp::getPlayerTrans();
        f32 y = playerPos->y;
        sead::Vector3f* actorTrans = &al::getTrans(this);
        if (actorTrans->y + 50.0f > y) al::sendMsg42(other, self);
    }
}

void Kinopio::startClipped()
{
    al::setQuat(this, mInitQuat);
    al::LiveActor::startClipped();
}

void Kinopio::init(const al::ActorInitInfo& info)
{
    f32 colorFrame;
    s32 argWaitKind;
    s32 isUsePropeller[2];
    const char* actionName;
    al::initActor(this, info);
    al::startMclAnim(this, "Color");
    colorFrame = 0.0f;
    al::tryGetArg0(&colorFrame, info);
    al::setMclAnimFrame(this, colorFrame);
    al::setMclAnimFrameRate(this, 0.0f);
    argWaitKind = 0;
    al::tryGetArg1(&argWaitKind, info);
    s32 initWaitKind = argWaitKind;
    if (initWaitKind != 0) {
        if (initWaitKind == 1) {
            mWaitKind = 1;
            al::initNerve(this, &sKinopioNrvJoy, 0);
            goto L37;
        }
        if (initWaitKind == 2) {
            mWaitKind = 2;
            al::initNerve(this, &sKinopioNrvScare, 0);
            goto L37;
        }
    }
    mWaitKind = 0;
    al::initNerve(this, &sKinopioNrvWait, 0);
L37:;
    al::tryGetArg2(&mRailSpeed, info);
    al::tryGetArg3(&mWalkKind, info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
        s32 walkKind = mWalkKind;
        if (walkKind == 0) {
            actionName = "WalkSlowly";
        } else {
            if (walkKind != 1) goto L52;
            actionName = "Walk";
        }
        al::tryStartAction(this, actionName);
    L52:;
        al::setNerve(this, &sKinopioNrvRailMove);
    }
    field<u8>(isUsePropeller, 0x0) = 0;
    al::tryGetArg5((bool*)isUsePropeller, info);
    if (field<u8>(isUsePropeller, 0x0) != 0) {
        mPropeller = new KinopioPropeller(this, info);
    }
    al::tryGetArg7(&mItemKind, info);
    if (mItemKind == 1) rp::initItemOneUp(this, info, 1);
    sead::Quatf* actorQuat = &al::getQuat(this);
    mInitQuat.x = actorQuat->x;
    mInitQuat.y = actorQuat->y;
    mInitQuat.z = actorQuat->z;
    mInitQuat.w = actorQuat->w;
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    mHelpSeRepeater = new SeRepeater(0x1E, 0x96);
    al::trySyncStageSwitchAppear(this);
    al::trySyncStageSwitchKill(this);
}

void KinopioNrvTurn::execute(al::NerveKeeper* keeper)
{
    Kinopio* host = (Kinopio*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host, "Turn");
        host->mFaceStep = 0;
    }
    sead::Vector3f lookAtPos = sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&lookAtPos);
    if (host->mItemKind != 0 && !host->mIsItemThrown) {
        const sead::Vector3f& playerPos = rp::getPlayerPos();
        sead::Vector3f frontDir;
        al::calcFrontDir(&frontDir, host);
        if (al::isNear(host, playerPos, 200.0f) && al::isFaceToTargetDegree(host, playerPos, frontDir, 16.0f)) {
            al::setNerve(host, &sKinopioNrvTakeOut);
            return;
        }
    }
    if (al::isNear(host, rp::getPlayerPos(), 250.0f)) {
        al::startMtpAnim(host, "Smile");
        if (!host->mIsSmile && (host->mItemKind == 0 || host->mIsItemThrown)) {
            al::startSeByName((al::IUseAudioKeeper*)((u8*)host + 0x8), "SeSvKinopioSmile");
            host->mIsSmile = true;
        }
    } else {
        al::startMtpAnim(host, "Blink");
        host->mIsSmile = false;
    }

    const sead::Vector3f& playerPos = rp::getPlayerPos();
    sead::Vector3f frontDir;
    al::calcFrontDir(&frontDir, host);
    if (al::isNear(host, playerPos, 500.0f) && !al::isFaceToTargetDegreeHV(host, playerPos, frontDir, 1.0f, 180.0f)) {
        sead::Vector3f toPlayer;
        toPlayer.setSub(rp::getPlayerPos(), al::getTrans(host));
        sead::Vector3f turnDir = toPlayer;
        al::normalizeOrDirZ(&turnDir);
        al::turnQuatToDirection(host, turnDir, 5.0f);
        host->mFaceStep = 0;
        return;
    }
    if (++host->mFaceStep == 10) al::setNerve(host, &sKinopioNrvWait);
}

void KinopioNrvWait::execute(al::NerveKeeper* a1)
{
    ((Kinopio*)a1->mHost)->exeWait();
}

void Kinopio::calcAnim()
{
    al::LiveActor::calcAnim();
    KinopioPropeller* propeller = mPropeller;
    if (!propeller) return;
    propeller->updateMtx();
}

Kinopio::Kinopio(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 unitY = flt((s32)data_00430504);
    f32 unitZ = data_00430508;
    f32 unitW = flt((s32)data_0043050C);
    mInitQuat.x = sead::Quatf::unit.x;
    mInitQuat.y = unitY;
    mInitQuat.z = unitZ;
    mInitQuat.w = unitW;
    mFaceStep = 0;
    mItemKind = 0;
    mIsItemThrown = false;
    mPropeller = NULL;
    mIsSmile = false;
    mRailSpeed = 2.0f;
    mWaitKind = 0;
    mWalkKind = 0;
    mHelpSeRepeater = NULL;
}

void LuigiNrvHelp::execute(al::NerveKeeper* a1)
{
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isGreaterEqualStep(host, 0x1E)) {
        if (host->mHelpSeStep == 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvLuigiHelpMeFar");
        s32 seCounter = host->mHelpSeStep + 1;
        host->mHelpSeStep = seCounter;
        if (seCounter >= 0x96) host->mHelpSeStep = 0;
    }
}

void KinopioNrvJoy::execute(al::NerveKeeper* a1)
{
    sead::Vector3f turnDir;
    sead::Vector3f frontDir;
    sead::Vector3f toPlayer;
    Kinopio* host = (Kinopio*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Joy");
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    al::calcFrontDir(&frontDir, host);
    if (al::isNear(host, *playerTrans, 500.0f) && !al::isFaceToTargetDegreeHV(host, *playerTrans, frontDir, 1.0f, 180.0f)) {
        sead::Vector3f* playerTrans2 = &rp::getPlayerPos();
        toPlayer.setSub(*playerTrans2, al::getTrans(host));
        turnDir = toPlayer;
        al::normalizeOrDirZ(&turnDir);
        al::turnQuatToDirection(host, turnDir, 5.0f);
    }
}

void KinopioNrvScare::execute(al::NerveKeeper* a1)
{
    Kinopio* host = (Kinopio*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Scare");
    if (!al::isNear(host, rp::getPlayerPos(), 5500.0f)) return;
    host->mHelpSeRepeater->update(&((al::IUseAudioKeeper&)*host), "SeSvKinopioHelpNear");
}

void KinopioNrvRailMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f turnDir;
    Kinopio* host = (Kinopio*)a1->mHost;
    sead::Vector3f* railDir = &al::getRailDir(host);
    f32 dirX = railDir->x;
    f32 dirY = railDir->y;
    turnDir.z = railDir->z;
    turnDir.x = dirX;
    turnDir.y = dirY;
    if (!al::isLoopRail(host)) turnDir.setMul(turnDir, -1.0f);
    al::turnQuatToDirection(host, turnDir, 180.0f);
    al::moveSyncRailTurn(host, host->mRailSpeed);
    if (al::isRailReachedGoal(host)) al::setNerve(host, &sKinopioNrvRailTurn);
}

void KinopioNrvSpin::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    Kinopio* host = (Kinopio*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Spin");
    if (!al::isActionEnd(host)) return;
    if (!al::isExistRail(host)) {
        if (host->mWaitKind == 1) {
            al::setNerve(host, &sKinopioNrvJoy);
            return;
        }
        al::setNerve(host, &sKinopioNrvWait);
        return;
    }
    s32 walkKind = host->mWalkKind;
    if (walkKind == 0) {
        actionName = "WalkSlowly";
    } else {
        if (walkKind != 1) goto L1C;
        actionName = "Walk";
    }
    al::tryStartAction(host, actionName);
L1C:;
    al::setNerve(host, &sKinopioNrvRailTurn);
}

void KinopioNrvTakeOut::execute(al::NerveKeeper* a1)
{
    sead::Vector3f itemTrans;
    Kinopio* host = (Kinopio*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "TakeOut");
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSvKinopioThrowItem");
        s32 itemKind = host->mItemKind;
        host->mIsItemThrown = true;
        if (itemKind == 1) {
            sead::Vector3f* actorTrans = &al::getTrans(host);
            f32 transX = actorTrans->x;
            f32 transY = actorTrans->y;
            itemTrans.z = actorTrans->z;
            itemTrans.x = transX;
            itemTrans.y = transY;
            itemTrans.y = transY + 100.0f;
            rp::appearOneUpPopUpForward(host, itemTrans, al::getQuat(host));
            rp::startItemAppearSe(&((al::IUseAudioKeeper&)*host), cItemType_OneUp, 0);
        } else if (itemKind == 2 && al::isValidStageSwitchA(&((al::IUseStageSwitch&)*host))) {
            al::onStageSwitchA(&((al::IUseStageSwitch&)*host));
        }
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sKinopioNrvWait);
}

void KinopioNrvReaction::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    Kinopio* host = (Kinopio*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (!al::isActionEnd(host)) return;
    if (!al::isExistRail(host)) {
        if (host->mWaitKind == 1) {
            al::setNerve(host, &sKinopioNrvJoy);
            return;
        }
        al::setNerve(host, &sKinopioNrvWait);
        return;
    }
    s32 walkKind = host->mWalkKind;
    if (walkKind == 0) {
        actionName = "WalkSlowly";
    } else {
        if (walkKind != 1) goto L1C;
        actionName = "Walk";
    }
    al::tryStartAction(host, actionName);
L1C:;
    al::setNerve(host, &sKinopioNrvRailTurn);
}

void KinopioNrvTrampled::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    Kinopio* host = (Kinopio*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Trampled");
    if (!al::isActionEnd(host)) return;
    if (!al::isExistRail(host)) {
        if (host->mWaitKind == 1) {
            al::setNerve(host, &sKinopioNrvJoy);
            return;
        }
        al::setNerve(host, &sKinopioNrvWait);
        return;
    }
    s32 walkKind = host->mWalkKind;
    if (walkKind == 0) {
        actionName = "WalkSlowly";
    } else {
        if (walkKind != 1) goto L1C;
        actionName = "Walk";
    }
    al::tryStartAction(host, actionName);
L1C:;
    al::setNerve(host, &sKinopioNrvRailTurn);
}

void KinopioNrvRailTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f turnDir;
    Kinopio* host = (Kinopio*)a1->mHost;
    sead::Vector3f* railDir = &al::getRailDir(host);
    f32 dirX = railDir->x;
    f32 dirY = railDir->y;
    turnDir.z = railDir->z;
    turnDir.x = dirX;
    turnDir.y = dirY;
    if (!al::isLoopRail(host)) turnDir.setMul(turnDir, -1.0f);
    al::turnQuatToDirection(host, turnDir, 5.0f);
    if (al::isGreaterEqualStep(host, 0x28)) al::setNerve(host, &sKinopioNrvRailMove);
}
