#include "Npc/PeachForTitle.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PeachForTitleNrvReaction.hpp"
#include "Library/Nerve/PeachForTitleNrvTrampled.hpp"
#include "Library/Nerve/PeachForTitleNrvTurn.hpp"
#include "Library/Nerve/PeachForTitleNrvWaitA.hpp"
#include "Library/Nerve/PeachForTitleNrvWaitB.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/Grass.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool PeachForTitle::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v4;
    if (!al::isNerve(this, &sPeachForTitleNrvTrampled) && (!al::isNerve(this, &sPeachForTitleNrvReaction) || !al::isLessStep(this, 7))) {
        if (al::isMsgPlayerTrample(msg) || rp::isMsgHipDrop5Or8(msg)) {
            al::setNerve(this, &sPeachForTitleNrvTrampled);
            return true;
        }
        v4 = rp::isMsgRollingAttack15(msg);
        if (v4) {
            al::setNerve(this, &sPeachForTitleNrvReaction);
            return true;
        }
    } else {
        v4 = false;
    }
    return v4;
}

void PeachForTitle::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if ((al::isNerve(this, &sPeachForTitleNrvTrampled) && al::isLessStep(this, 7)) || !al::isSensorName(self, "Body")) return;
    al::sendMsgPushAndKillVelocityToTarget(this, self, other);
}

void PeachForTitle::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sPeachForTitleNrvWaitA, 0);
    makeActorAppeared();
}

PeachForTitle::PeachForTitle(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTurnStep = 0;
}

void PeachForTitleNrvTurn::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir2;
    sead::Vector3f frontDir;
    sead::Vector3f toPlayer;
    PeachForTitle* host = (PeachForTitle*)a1->mHost;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    al::calcFrontDir(&frontDir, host);
    if ((al::isFaceToTargetDegreeHV(host, *vector3f, frontDir, 5.0f, 180.0f) ^ 1) == 0) {
        s32 v4 = host->mTurnStep + 1;
        host->mTurnStep = v4;
        if (v4 == 0xA) {
            if (!al::isNear(host, rp::getPlayerPos(), 500.0f)) {
                al::setNerve(host, &sPeachForTitleNrvWaitA);
                return;
            }
            al::setNerve(host, &sPeachForTitleNrvWaitB);
        }
    } else {
        sead::Vector3f* vector3f2 = &rp::getPlayerPos();
        frontDir2.setSub(*vector3f2, al::getTrans(host));
        toPlayer = frontDir2;
        al::normalizeOrDirZ(&toPlayer);
        al::turnQuatToDirection(host, toPlayer, 5.0f);
        host->mTurnStep = 0;
    }
}

void PeachForTitleNrvWaitA::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    PeachForTitle* host = (PeachForTitle*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "WaitA");
        host->mTurnStep = 0;
    }
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    al::calcFrontDir(&frontDir, host);
    if ((al::isFaceToTargetDegreeHV(host, *vector3f, frontDir, 5.0f, 180.0f) ^ 1) != 0) {
        s32 v7 = host->mTurnStep + 1;
        host->mTurnStep = v7;
        if (v7 == 0xA) {
            al::setNerve(host, &sPeachForTitleNrvTurn);
            return;
        }
    }
    if (!al::isNear(host, rp::getPlayerPos(), 500.0f)) return;
    al::setNerve(host, &sPeachForTitleNrvWaitB);
}

void PeachForTitleNrvReaction::execute(al::NerveKeeper* a1)
{
    PeachForTitle* host = (PeachForTitle*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Reaction");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPeachForTitleNrvWaitB);
}

void PeachForTitleNrvTrampled::execute(al::NerveKeeper* a1)
{
    PeachForTitle* host = (PeachForTitle*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Trampled");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPeachForTitleNrvWaitB);
}

void PeachForTitleNrvWaitB::execute(al::NerveKeeper* a1)
{
    sead::Vector3f frontDir;
    PeachForTitle* host = (PeachForTitle*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "WaitB");
        host->mTurnStep = 0;
    }
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    al::calcFrontDir(&frontDir, host);
    if ((al::isFaceToTargetDegreeHV(host, *vector3f, frontDir, 5.0f, 180.0f) ^ 1) != 0) {
        s32 v7 = host->mTurnStep + 1;
        host->mTurnStep = v7;
        if (v7 == 0xA) {
            al::setNerve(host, &sPeachForTitleNrvTurn);
            return;
        }
    }
    if (al::isNear(host, rp::getPlayerPos(), 500.0f)) return;
    al::setNerve(host, &sPeachForTitleNrvWaitA);
}
