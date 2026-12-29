#include "Enemy/DossunTrace.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/DossunTraceNrvAppear.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KickStone.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void DossunTrace::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, mArchiveName, NULL);
    al::initNerve(this, &sDossunTraceNrvAppear, 0);
    makeActorDead();
}

DossunTrace::DossunTrace(const sead::SafeString& name, const char* archiveName)
    : al::MapObjActor(name)
{
    mArchiveName = archiveName;
}

void DossunTraceNrvAppear::execute(al::NerveKeeper* a1)
{
    const char* actionName;
    DossunTrace* host = (DossunTrace*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    if (al::getRandom() < 0.5f) {
        actionName = "AppearA";
    } else {
        actionName = "AppearB";
    }
    al::tryStartAction(host, actionName);
}
