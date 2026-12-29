#include "Library/Switch/StageSwitchA.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveKeeperSetNerve.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchDirector.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void al::startNerveAction(al::LiveActor* actor, const char* actionName)
{
    al::ActorActionKeeper* actorActionKeeper = actor->mActorActionKeeper;
    if (actorActionKeeper) actorActionKeeper->startAction(actionName);
    alNerveFunction::setNerveAction(actor, actionName);
}

bool al::listenStageSwitchOnA(al::IUseStageSwitch* user, const al::FunctorBase& functor)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchListener* listener;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_A);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return false;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734()) {
        listener = new al::StageSwitchListener();
        (listener)->setOnFunctor(functor);
        al::LiveActorKit* liveActorKit = al::getLiveActorKit();
        liveActorKit->mStageSwitchDirector->registerListener(listener, stageSwitchAccesser);
        return true;
    }
    return false;
}

bool al::initStageSwitchA(al::IUseStageSwitch* user, const al::ActorInitInfo& info)
{
    if (!user->getStageSwitchKeeper()) user->initStageSwitchKeeper();
    return user->getStageSwitchKeeper()->initForRead(cStageSwitchKind_A, *info.mPlacementInfo);
}
