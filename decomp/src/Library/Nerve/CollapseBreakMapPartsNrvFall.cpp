#include "Library/Nerve/CollapseBreakMapPartsNrvFall.hpp"

#include "Item/CoinRing.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/CollapseBreakMapParts.hpp"
#include "MapObj/CollapseMapPartsFallSign.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObj.hpp"

const char* CollapseBreakMapPartsNrvFall::getActionName()
{
    return "Fall";
}

void CollapseBreakMapPartsNrvFall::execute(al::NerveKeeper* nerveKeeper)
{
    CollapseBreakMapParts* host = (CollapseBreakMapParts*)nerveKeeper->mHost;
    if (al::isFirstStep(host)) {
        al::hideModelIfShow(host);
        al::startSeByAction(&((al::IUseAudioKeeper&)*host), "FallStart");
    }
    al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocity(host, 0.9f);
    if (!al::isGreaterStep(host, host->mFallTime) || al::isNerve(host, &sCollapseBreakMapPartsNrvBreak)) return;
    al::invalidateCollisionParts(host);
    if (host->mBreakModel->mFlags.mIsDead) {
        al::LiveActor* breakModel = host->mBreakModel;
        breakModel->appear();
    }
    al::tryStartActionIfExist(host->mBreakModel, "Fall");
    al::startNerveAction(host, "Break");
    al::invalidateClipping(host);
}
