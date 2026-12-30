#include "Npc/Luigi.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/LuigiNrvJoy.hpp"
#include "Library/Nerve/LuigiNrvReaction.hpp"
#include "Library/Nerve/LuigiNrvSpin.hpp"
#include "Library/Nerve/LuigiNrvTrampled.hpp"
#include "Library/Nerve/LuigiNrvTurn.hpp"
#include "Library/Nerve/LuigiNrvWait.hpp"
#include "Library/Nerve/LuigiNrvWaitSwitch.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/Grass.hpp"
#include "Math/Vector.hpp"
#include "Npc/Kinopio.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003BFF4C[];
extern u8 data_003BFF54[];

bool Luigi::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if ((!al::isNerve(this, &sLuigiNrvTrampled) || !al::isLessStep(this, 0xC)) && (!al::isNerve(this, &sLuigiNrvReaction) || !al::isLessStep(this, 0xC)) && (!al::isNerve(this, &sLuigiNrvSpin) || !al::isLessStep(this, 0xC))) {
        if (al::isMsgPlayerTrample(msg) || rp::isMsgPlayerHipDropAll(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::setNerve(this, &sLuigiNrvTrampled);
            return true;
        }
        if (al::isMsgPlayerTailAttack(msg)) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            al::setNerve(this, &sLuigiNrvSpin);
            return true;
        }
        if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangReflect(msg)) {
            if (!rp::isMsgRollingAttack15(msg)) return false;
            sead::Vector3f* playerPos = &rp::getPlayerTrans();
            f32 y = playerPos->y;
            sead::Vector3f* trans = &al::getTrans(this);
            if (!(trans->y + 50.0f > y)) return false;
        }
        if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerBoomerangReflect(msg)) rp::startHitReactionAttackerByMsg(msg, self, other);
        al::setNerve(this, &sLuigiNrvReaction);
        return true;
    }
    return false;
}

void Luigi::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if ((!al::isNerve(this, &sLuigiNrvTrampled) || !al::isLessStep(this, 0xC)) && al::isSensorName(self, "Body")) {
        sead::Vector3f* playerPos = &rp::getPlayerTrans();
        f32 y = playerPos->y;
        sead::Vector3f* trans = &al::getTrans(this);
        if (trans->y + 50.0f > y) al::sendMsg42(other, self);
    }
}

// Turns back while nobody sees it.
void Luigi::startClipped()
{
    al::setQuat(this, mInitQuat);
    al::LiveActor::startClipped();
}

void Luigi::init(const al::ActorInitInfo& info)
{
    s32 actionType;
    al::FunctorBase onSwitchOff;
    al::FunctorBase onSwitchOn;
    al::initActorWithArchiveName(this, info, "LuigiNpc", NULL);
    sead::Quatf* quat = &al::getQuat(this);
    mInitQuat.x = quat->x;
    mInitQuat.y = quat->y;
    mInitQuat.z = quat->z;
    mInitQuat.w = quat->w;
    actionType = 0;
    al::tryGetArg0(&actionType, info);
    s32 actionType2 = actionType;
    if (actionType2 != 0 && actionType2 == 1) {
        mActionType = 1;
        al::initNerve(this, &sLuigiNrvJoy, 0);
    } else {
        mActionType = 0;
        al::initNerve(this, &sLuigiNrvWait, 0);
    }
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchWriteB(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::initSwitchDeadOn(&((al::IUseStageSwitch&)*this), info);
    if (al::isValidStageSwitchA(&((al::IUseStageSwitch&)*this))) {
        copy<2>(&onSwitchOff.mFunction, (void*)data_003BFF54);
        field<s32>(&onSwitchOff, 0x0) = (s32)data_003D5DDC;
        onSwitchOff.mObject = this;
        copy<2>(&onSwitchOn.mFunction, (void*)data_003BFF4C);
        field<s32>(&onSwitchOn, 0x0) = (s32)data_003D5DDC;
        onSwitchOn.mObject = this;
        al::listenStageSwitchOnOffA(&((al::IUseStageSwitch&)*this), onSwitchOn, onSwitchOff);
    }
    if (al::isValidStageSwitchB(&((al::IUseStageSwitch&)*this))) al::setNerve(this, &sLuigiNrvWaitSwitch);
    if (!rp::isCurrentCourseCleared()) {
        al::trySyncStageSwitchAppear(this);
        return;
    }
    al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    kill();
}

Luigi::Luigi(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTurnStep = 0;
    mHelpSeStep = 0;
    mActionType = 0;
}

void LuigiNrvJoy::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerDir;
    sead::Vector3f front;
    sead::Vector3f vector;
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Joy");
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    al::calcFrontDir(&front, host);
    if (al::isNear(host, *playerTrans, 500.0f) && !al::isFaceToTargetDegree(host, *playerTrans, front, 1.0f)) {
        sead::Vector3f* targetTrans = &rp::getPlayerPos();
        vector.setSub(*targetTrans, al::getTrans(host));
        playerDir = vector;
        al::normalizeOrDirZ(&playerDir);
        al::turnQuatToDirection(host, playerDir, 5.0f);
    }
}

void LuigiNrvSpin::execute(al::NerveKeeper* a1)
{
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Spin");
    if (al::isActionEnd(host)) {
        s32 actionType = host->mActionType;
        if (actionType == 0) {
            al::setNerve(host, &sLuigiNrvWait);
            return;
        }
        if (actionType == 1) al::setNerve(host, &sLuigiNrvJoy);
    }
}

void LuigiNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f playerDir;
    sead::Vector3f front;
    sead::Vector3f vector;
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Turn");
        host->mTurnStep = 0;
    }
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    al::calcFrontDir(&front, host);
    if (al::isNear(host, *playerTrans, 500.0f) && !al::isFaceToTargetDegree(host, *playerTrans, front, 1.0f)) {
        sead::Vector3f* targetTrans = &rp::getPlayerPos();
        vector.setSub(*targetTrans, al::getTrans(host));
        playerDir = vector;
        al::normalize(&playerDir);
        al::turnQuatToDirection(host, playerDir, 5.0f);
        host->mTurnStep = 0;
    } else {
        s32 waitStep = host->mTurnStep + 1;
        host->mTurnStep = waitStep;
        if (waitStep == 0xA) al::setNerve(host, &sLuigiNrvWait);
    }
}

void LuigiNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f front;
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        host->mTurnStep = 0;
    }
    sead::Vector3f* playerTrans = &rp::getPlayerPos();
    al::calcFrontDir(&front, host);
    if (al::isNear(host, *playerTrans, 500.0f) && !al::isFaceToTargetDegree(host, *playerTrans, front, 1.0f)) {
        s32 seenStep = host->mTurnStep + 1;
        host->mTurnStep = seenStep;
        if (seenStep == 0xA) al::setNerve(host, &sLuigiNrvTurn);
    } else {
        host->mTurnStep = 0;
    }
}

void LuigiNrvReaction::execute(al::NerveKeeper* a1)
{
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (al::isActionEnd(host)) {
        s32 actionType = host->mActionType;
        if (actionType == 0) {
            al::setNerve(host, &sLuigiNrvWait);
            return;
        }
        if (actionType == 1) al::setNerve(host, &sLuigiNrvJoy);
    }
}

void LuigiNrvTrampled::execute(al::NerveKeeper* a1)
{
    Luigi* host = (Luigi*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Trampled");
    if (al::isActionEnd(host)) {
        s32 actionType = host->mActionType;
        if (actionType == 0) {
            al::setNerve(host, &sLuigiNrvWait);
            return;
        }
        if (actionType == 1) al::setNerve(host, &sLuigiNrvJoy);
    }
}
