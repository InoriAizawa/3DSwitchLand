#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/PeachRopeTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PeachRope::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "PeachRope", NULL);
    makeActorAppeared();
}

void PeachRope::kill()
{
    al::startHitReactionDeath(this);
    al::LiveActor::kill();
}

PeachRope::PeachRope(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}
