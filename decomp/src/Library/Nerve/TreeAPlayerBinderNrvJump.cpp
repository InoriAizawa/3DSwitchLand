#include "Library/Nerve/TreeAPlayerBinderNrvJump.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvEnd.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvLand.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void TreeAPlayerBinderNrvJump::execute(al::NerveKeeper* a1)
{
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->endBindByJump(&sTreeAJumpBindEndParam, true);
    al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvEnd);
}
