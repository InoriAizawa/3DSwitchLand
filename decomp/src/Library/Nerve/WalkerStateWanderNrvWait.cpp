#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/WalkerStateWander.hpp"
#include "Enemy/WalkerVelocity.hpp"
#include "Enemy/WalkerWanderAreaTarget.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Crt/MathF.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWalk.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"

void WalkerWanderArea::updateTarget(al::LiveActor* actor)
{
    sead::Vector3f vector;
    al::getRandomVector(&vector, 1.0f);
    al::normalizeOrZero(&vector);
    al::verticalizeVec(&vector, al::getGravity(actor), vector);
    mTarget.setMulAdd(mRadius, vector, mCenter);
}

void WalkerStateWanderNrvWait::execute(al::NerveKeeper* a1)
{
    WalkerStateWander* host = (WalkerStateWander*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host) && !al::isSklAnimPlaying(host->mActor, host->mWanderParam->mWaitActionName.cstr(), 0)) {
        const char* actionName = host->mWanderParam->mWaitActionName.cstr();
        al::tryStartAction(host->mActor, actionName);
    }
    rp::updateWalkerVelocity(host->mActor, host->mParam);
    if (!al::isGreaterStep((al::IUseNerve*)host, host->mWanderParam->mWaitTime)) return;
    host->mWanderArea->updateTarget(host->mActor);
    al::setNerve((al::LiveActor*)host, &sWalkerStateWanderNrvWalk);
}
