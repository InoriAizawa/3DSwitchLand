#include "Library/Nerve/TreeAPlayerBinderNrvTurn.hpp"

#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvClimb.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvHang.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvJump.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/TreeAPlayerBinder.hpp"

void TreeAPlayerBinderNrvTurn::execute(al::NerveKeeper* a1)
{
    ((TreeAPlayerBinder*)a1->mHost)->exeTurn("TreeTurn", &sTreeAPlayerBinderNrvHang, &sTreeAPlayerBinderNrvJump);
}
