#include "Library/Nerve/TreeAPlayerBinderNrvHandStandJump.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeANrvJump.hpp"
#include "Library/Nerve/TreeANrvShake.hpp"
#include "Library/Nerve/TreeANrvWait.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvEnd.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvLand.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/TreeAParts.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void TreeA::startJump()
{
    if (!al::isNerve(this, &sTreeANrvWait) && !al::isNerve(this, &sTreeANrvShake)) return;
    al::setNerve(this, &sTreeANrvJump);
}

void TreeAPlayerBinderNrvHandStandJump::execute(al::NerveKeeper* a1)
{
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->mTree->startJump();
    host->endBindByJump(&sTreeAHandStandJumpBindEndParam, false);
    al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvEnd);
}
