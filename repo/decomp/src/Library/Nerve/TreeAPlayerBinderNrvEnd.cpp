#include "Library/Nerve/TreeAPlayerBinderNrvEnd.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/TreeA.hpp"
#include "Player/TreeAPlayerBinder.hpp"

void TreeAPlayerBinderNrvEnd::execute(al::NerveKeeper* a1)
{
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mTree->endBind();
    if (!al::isStep((al::IUseNerve*)host, 0x14)) return;
    al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvWait);
}
