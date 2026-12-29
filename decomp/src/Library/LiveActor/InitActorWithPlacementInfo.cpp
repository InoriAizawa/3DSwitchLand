#include "Library/LiveActor/InitActorWithPlacementInfo.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"

void al::initCreateActorWithPlacementInfo(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    actor->init(info);
}
