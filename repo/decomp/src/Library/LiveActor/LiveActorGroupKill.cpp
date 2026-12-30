#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Types.hpp"

void al::LiveActorGroup::makeActorDeadAll()
{
    for (s32 i = 0; mActorNum > i; i++) {
        al::LiveActor* actors = mActors[i];
        actors->makeActorDead();
    }
}
