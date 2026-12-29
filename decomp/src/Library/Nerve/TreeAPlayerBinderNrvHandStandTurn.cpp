#include "Library/Nerve/TreeAPlayerBinderNrvHandStandTurn.hpp"

#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandJump.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHandStandWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void TreeAPlayerBinderNrvHandStandTurn::execute(al::NerveKeeper* a1)
{
    ((TreeAPlayerBinder*)a1->mHost)->exeTurn("TreeHandStandTurn", &sTreeAPlayerBinderNrvHandStandWait, &sTreeAPlayerBinderNrvHandStandJump);
}
