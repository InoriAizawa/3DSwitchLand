#include "Library/Execute/ExecutorActorCalcAnim.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorActorCalcAnim::ExecutorActorCalcAnim(const char* name)
{
    mName = name;
    mActorNum = 0;
    mActiveActorNum = 0;
    mActiveActors = NULL;
}

void al::ExecutorActorCalcAnim::execute()
{
    for (s32 i = 0; mActiveActorNum > i; i++) {
        al::LiveActor* activeActors = mActiveActors[i];
        activeActors->calcAnim();
    }
}
