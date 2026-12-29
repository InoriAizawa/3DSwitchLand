#include "MapObj/RailDot.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NrvRailDot__RailDotNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/RailDotTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void RailDot::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "RailDot", NULL);
    al::initNerve(this, &sRailDotNrvWait, 0);
    makeActorAppeared();
}

RailDot::RailDot(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}

void NrvRailDot::RailDotNrvWait::execute(al::NerveKeeper* a1)
{

}
