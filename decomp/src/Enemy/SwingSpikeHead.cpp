#include "Enemy/SwingSpikeHead.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/SwingSpike.hpp"
#include "Types.hpp"

bool SwingSpikeHead::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    SwingSpike* parent = mParent;
    if (!parent) return (s32)parent;
    return parent->receiveMsg(msg, other, self);
}

void SwingSpikeHead::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    SwingSpike* parent = mParent;
    if (!parent) return;
    parent->attackSensor(self, other);
}

void SwingSpikeHead::init(const al::ActorInitInfo& info)
{
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "SwingSpikeHead", NULL);
    makeActorAppeared();
}

SwingSpikeHead::SwingSpikeHead(SwingSpike* a1)
    : al::MapObjActor("\223\123\213\205" /* 鉄球 */)
{
    mParent = a1;
}
