#include "Library/Execute/ExecutorActorMovementCalcAnim.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorActorMovementCalcAnim::ExecutorActorMovementCalcAnim(const char* name)
{
    mName = name;
    mActorNum = 0;
    mActiveActorNum = 0;
    mActiveActors = NULL;
}

void al::ExecutorActorMovementCalcAnim::execute()
{
    for (s32 i = 0; mActiveActorNum > i; i++) {
        al::LiveActor* actor = mActiveActors[i];
        actor->movement();
        al::LiveActor* actor2 = mActiveActors[i];
        actor2->calcAnim();
    }
}
