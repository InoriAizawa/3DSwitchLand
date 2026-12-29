#include "Library/Execute/ExecutorActorMovement.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorActorMovement::ExecutorActorMovement(const char* name)
{
    mName = name;
    mActorNum = 0;
    mActiveActorNum = 0;
    mActiveActors = NULL;
}

void al::ExecutorActorMovement::execute()
{
    for (s32 i = 0; mActiveActorNum > i; i++) {
        al::LiveActor* activeActors = mActiveActors[i];
        activeActors->movement();
    }
}
