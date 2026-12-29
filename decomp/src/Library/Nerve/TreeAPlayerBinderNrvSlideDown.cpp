#include "Library/Nerve/TreeAPlayerBinderNrvSlideDown.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/TreeAPlayerBinder.hpp"

void TreeAPlayerBinderNrvSlideDown::execute(al::NerveKeeper* a1)
{
    ((TreeAPlayerBinder*)a1->mHost)->exeSlideDown();
}
