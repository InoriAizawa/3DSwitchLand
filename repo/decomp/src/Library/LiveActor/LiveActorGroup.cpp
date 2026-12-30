#include "Library/LiveActor/LiveActorGroup.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::LiveActorGroup::registerActor(al::LiveActor* a1)
{
    mActors[mActorNum] = a1;
    mActorNum++;
}

al::LiveActorGroup::LiveActorGroup(const char* name, s32 maxActorNum)
{
    mName = name;
    mActorNum = 0;
    mActors = NULL;
    mMaxActorNum = maxActorNum;
    mActors = (al::LiveActor**)operator new[](maxActorNum << 2);
}
