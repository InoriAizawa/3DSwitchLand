#include "Library/Nerve/WalkerStateWanderNrvWalk.hpp"

#include "Enemy/WalkerStateWander.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void WalkerStateWanderNrvWalk::execute(al::NerveKeeper* a1)
{
    ((WalkerStateWander*)a1->mHost)->exeWalk();
}
