#include "Library/Nerve/TreeAPlayerBinderNrvCatch.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/TreeAPlayerBinder.hpp"

void TreeAPlayerBinderNrvCatch::execute(al::NerveKeeper* a1)
{
    ((TreeAPlayerBinder*)a1->mHost)->exeCatch();
}
