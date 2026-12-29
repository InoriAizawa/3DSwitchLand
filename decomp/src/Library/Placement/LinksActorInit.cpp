#include "Library/Placement/LinksActorInit.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Types.hpp"

void al::initLinksActor(al::LiveActor* actor, const al::ActorInitInfo& info, s32 index)
{
    al::ByamlIter linkIter;
    al::getLinksInfoByIndex(&linkIter, info, index);
    al::ActorInitInfo linkInfo;
    al::initActorInitInfo(&linkInfo, &linkIter, info);
    actor->init(linkInfo);
}
