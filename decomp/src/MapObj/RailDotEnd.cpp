#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NrvRailDotEnd__RailDotEndNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/RailDotEndTypes.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void RailDotEnd::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "RailDotEnd", NULL);
    al::initNerve(this, &sRailDotEndNrvWait, 0);
    makeActorAppeared();
}

RailDotEnd::RailDotEnd(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{

}

void NrvRailDotEnd::RailDotEndNrvWait::execute(al::NerveKeeper* a1)
{

}
