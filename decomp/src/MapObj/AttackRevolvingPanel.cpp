#include "MapObj/AttackRevolvingPanel.hpp"

#include "Enemy/HitSensor.hpp"
#include "Enemy/PooSpanner.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/AttackRevolvingPanelNrvRotate.hpp"
#include "Library/Nerve/AttackRevolvingPanelNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

bool AttackRevolvingPanel::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 isReceived;
    if ((al::isMsgPlayerRollingAttack(msg) || rp::isMsgHipDrop5Or8(msg) || al::isMsgUpperPunch(msg)) && al::isNerve(this, &sAttackRevolvingPanelNrvWait)) {
        al::setNerve(this, &sAttackRevolvingPanelNrvRotate);
        al::onDrawClipping(this);
        al::invalidateCollisionParts(this);
        if (!al::isMsgUpperPunch(msg)) {
            isReceived = 1;
            return isReceived;
        }
    }
    isReceived = 0;
    return isReceived;
}

void AttackRevolvingPanel::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initMapPartsActor(this, info);
    al::initNerve(this, &sAttackRevolvingPanelNrvWait, 0);
    sead::Quatf* quat = &al::getQuat(this);
    mInitQuat.x = quat->x;
    mInitQuat.y = quat->y;
    mInitQuat.z = quat->z;
    mInitQuat.w = quat->w;
    makeActorAppeared();
}

void AttackRevolvingPanel::control()
{
    al::setQuatRotatedXDirDegree(this, mInitQuat, mRotateDegree);
}

AttackRevolvingPanel::AttackRevolvingPanel(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mInitQuat = *&sead::Quatf::unit;
    mRotateDegree = 0.0f;
}

void AttackRevolvingPanelNrvWait::execute(al::NerveKeeper* a1)
{
    AttackRevolvingPanel* host = (AttackRevolvingPanel*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartActionIfExist(host, "Wait");
    al::validateCollisionParts(host);
}

void AttackRevolvingPanelNrvRotate::execute(al::NerveKeeper* a1)
{
    AttackRevolvingPanel* host = (AttackRevolvingPanel*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startHitReactionStart(host);
        al::tryStartActionIfExist(host, "Rotate");
    }
    host->mRotateDegree = al::modf(al::calcNerveEaseValue(host, 0x19, 0.0f, 720.0f) + 360.0f, 360.0f);
    if (!al::isGreaterStep(host, 0x19)) return;
    al::startHitReactionEnd(host);
    al::setNerve(host, &sAttackRevolvingPanelNrvWait);
}
