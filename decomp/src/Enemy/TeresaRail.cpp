#include "Enemy/TeresaRail.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/EnemyBlowDownMsg.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorTurnToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/TeresaRailNrvDie.hpp"
#include "Library/Nerve/TeresaRailNrvMove.hpp"
#include "Library/Nerve/TeresaRailNrvReaction.hpp"
#include "Library/Nerve/TeresaRailNrvReactionAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool TeresaRail::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v3;
    if (!al::isNerve(this, &sTeresaRailNrvReaction) && !al::isNerve(this, &sTeresaRailNrvDie)) {
        v3 = al::isSensorName(self, "Body");
        if (v3) {
            if (al::isMsgPlayerFireBallAttack(msg) || al::isMsgPlayerTailAttack(msg) || al::isMsgPlayerBoomerangAttack(msg) || al::isMsgKickKouraAttack(msg) || al::isMsg9(msg) || al::isMsgKickStoneAttack(msg)) {
                al::setNerve(this, &sTeresaRailNrvReaction);
                rp::startHitReactionAttackerByMsg(msg, self, other);
                return false;
            }
            v3 = al::isMsgPlayerInvincibleAttack(msg);
            if (v3) {
                al::setNerve(this, &sTeresaRailNrvDie);
                return true;
            }
        }
    } else {
        v3 = false;
    }
    return v3;
}

void TeresaRail::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sTeresaRailNrvDie) || al::isNerve(this, &sTeresaRailNrvReaction) || !al::isSensorName(self, "Attack")) return;
    al::sendMsgEnemyAttack(other, self);
}

void TeresaRail::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    if (!al::isExistRail(info)) {
        kill();
        return;
    }
    initRailKeeper(info);
    al::setSyncRailToNearestPos(this);
    al::tryGetArg0(&mMoveSpeed, info);
    al::tryGetArg1(&mWaveFrame, info);
    al::initJointLocalTransController(this, &mEyeOffset, "Eye");
    al::initNerve(this, &sTeresaRailNrvMove, 0);
    rp::initItemCoin(this, info, 1);
    makeActorAppeared();
}

void TeresaRail::control()
{
    sead::Vector3f vector;
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    vector.z = vector3f->z;
    vector.x = x;
    s32 waveFrame = mWaveFrame;
    vector.y = y + sinF((f32)(waveFrame * 0xA) * 0.017453292f) * 15.0f;
    al::setTrans(this, vector);
    mWaveFrame++;
}

void TeresaRailNrvMove::execute(al::NerveKeeper* a1)
{
    ((TeresaRail*)a1->mHost)->exeMove();
}

TeresaRail::TeresaRail(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mMoveSpeed = 5.0f;
    mWaveFrame = 0;
    mEyeOffset = *&sead::Vector3f::zero;
}

void TeresaRailNrvDie::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    TeresaRail* host = (TeresaRail*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Die");
    if (al::isActionEnd(host)) {
        al::startHitReactionDeath(host);
        vector.setAdd(al::getTrans(host), sTeresaRailCoinOffset);
        vector2 = vector;
        rp::appearCountUpCoin(host, vector2);
        host->kill();
    }
}

void TeresaRailNrvReaction::execute(al::NerveKeeper* keeper)
{
    TeresaRail* host = (TeresaRail*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host, "Reaction");
        al::hideShadow(host);
    }
    al::turnToTarget(host, rp::getPlayerTrans(), 3.0f);
    al::moveSyncRailTurn(host, host->mMoveSpeed);
    if (al::isActionEnd(host)) al::setNerve(host, &sTeresaRailNrvReactionAppear);
}

void TeresaRailNrvReactionAppear::execute(al::NerveKeeper* keeper)
{
    TeresaRail* host = (TeresaRail*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::tryStartAction(host, "ReactionAppear");
        al::showShadow(host);
    }
    al::turnToTarget(host, rp::getPlayerTrans(), 3.0f);
    al::moveSyncRailTurn(host, host->mMoveSpeed);
    if (al::isActionEnd(host)) al::setNerve(host, &sTeresaRailNrvMove);
}
