#include "Library/Nerve/BlockStateItemNrvWait.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateItem.hpp"

void BlockStateItemNrvWait::execute(al::NerveKeeper* a1)
{
    BlockStateItem* host = (BlockStateItem*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    al::tryStartAction(host->mActor, "Wait");
}
