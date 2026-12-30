#include "Demo/DemoPoleGoal.hpp"
#include "Demo/DemoSceneObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Types.hpp"

void DemoPoleGoal::startCut(s32 cut)
{
    const char* actionName = ((DemoSceneObj&)*this).getActionName(cut);
    if (rp::isDemoActionHideModel(actionName)) {
        makeActorDead();
        return;
    }
    if (rp::isDemoActionShowModel(actionName)) {
        makeActorAppeared();
        return;
    }
    if (!actionName) return;
    makeActorAppeared();
    al::tryStartAction(this, actionName);
}

void DemoPoleGoal::init(const al::ActorInitInfo& info, const al::ActorInitInfo& parentInfo)
{
    ((DemoSceneObj&)*this).DemoSceneObj::init(info, parentInfo);
    init(info);
}

void DemoPoleGoal::end()
{
    makeActorDead();
}
