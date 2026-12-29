#include "MapObj/KoopaDoorLast.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/TriangleWallCode.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nerve/KoopaDoorLastNrvEnd.hpp"
#include "Library/Nerve/KoopaDoorLastNrvEnter.hpp"
#include "Library/Nerve/KoopaDoorLastNrvOpen.hpp"
#include "Library/Nerve/KoopaDoorLastNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool KoopaDoorLast::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f frontDir;
    sead::Vector3f toDoor;
    bool v;
    if (!rp::isMsgBindStart(msg)) {
        if (rp::isMsgBindInit(msg)) {
            mPuppet = rp::startPlayerPuppet(self, other);
            rp::stopTimeLimit();
            rp::invalidateStageOperation();
            al::invalidateClipping(this);
            if (!rp::isPuppetActionPlaying(mPuppet, sead::SafeString("Move"))) {
                rp::startPuppetAction(mPuppet, sead::SafeString("RunCourseSelect"));
                rp::setPuppetAnimRate(mPuppet, 2.0f);
            }
            al::setNerve(this, &sKoopaDoorLastNrvEnter);
            return true;
        }
        v = rp::isMsgBindCancel(msg);
        if (v) {
            mPuppet = NULL;
            al::setNerve(this, &sKoopaDoorLastNrvEnd);
            return true;
        }
    } else {
        if (al::isNerve(this, &sKoopaDoorLastNrvOpen) && rp::isPlayerOnGround()) {
            al::calcFrontDir(&frontDir, this);
            toDoor.setSub(al::getTrans(this), other->mPosition);
            if (frontDir.x * toDoor.x + frontDir.y * toDoor.y + frontDir.z * toDoor.z > 300.0f) {
                v = true;
                return v;
            }
        }
        v = false;
    }
    return v;
}

void KoopaDoorLast::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "KoopaLastDoor", NULL);
    al::initNerve(this, &sKoopaDoorLastNrvWait, 0);
    makeActorAppeared();
}

void KoopaDoorLastNrvEnter::execute(al::NerveKeeper* a1)
{
    ((KoopaDoorLast*)a1->mHost)->exeEnter();
}

KoopaDoorLast::KoopaDoorLast(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
}

void KoopaDoorLastNrvEnd::execute(al::NerveKeeper* a1)
{

}

void KoopaDoorLastNrvOpen::execute(al::NerveKeeper* a1)
{
    KoopaDoorLast* host = (KoopaDoorLast*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Open");
}

void KoopaDoorLastNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    KoopaDoorLast* host = (KoopaDoorLast*)a1->mHost;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    vector.setSub(*vector3f, al::getTrans(host));
    toPlayer = vector;
    if (al::isNearZero(toPlayer, 1600.0f)) al::setNerve(host, &sKoopaDoorLastNrvOpen);
}
