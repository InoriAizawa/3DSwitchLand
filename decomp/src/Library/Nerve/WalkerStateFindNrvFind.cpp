#include "Library/Nerve/WalkerStateFindNrvFind.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateFind.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void WalkerStateFindNrvFind::execute(al::NerveKeeper* a1)
{
    WalkerStateFind* host = (WalkerStateFind*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        const char* p = host->mFindParam->mFindActionName.cstr();
        al::tryStartAction(host->mActor, p);
    }
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    al::turnVecToTarget(host->mActor, host->mFront, *vector3f, host->mFindParam->mTurnSpeedDegree);
    if (!al::isStep((al::IUseNerve*)host, host->mFindParam->mFindTime)) return;
    al::setNerve((al::LiveActor*)host, &sWalkerStateFindNrvJumpStart);
}
