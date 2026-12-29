#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NrvFlowerPot__FlowerPotNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/FlowerPotTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void FlowerPot::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "FlowerPot", NULL);
    al::initNerve(this, &sFlowerPotNrvWait, 0);
    makeActorAppeared();
}

FlowerPot::FlowerPot(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

void NrvFlowerPot::FlowerPotNrvWait::execute(al::NerveKeeper* a1)
{

}
