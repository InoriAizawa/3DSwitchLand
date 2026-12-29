#include "Library/Nerve/BlockStateRouletteNrvEnd.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateRoulette.hpp"

void BlockStateRouletteNrvEnd::execute(al::NerveKeeper* a1)
{
    BlockStateRoulette* host = (BlockStateRoulette*)a1->mHost;
    if (!al::isActionEnd(host->mActor)) return;
    host->kill();
}
