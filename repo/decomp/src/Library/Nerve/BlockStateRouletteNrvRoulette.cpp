#include "Library/Nerve/BlockStateRouletteNrvRoulette.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BlockStateRoulette.hpp"

void BlockStateRouletteNrvRoulette::execute(al::NerveKeeper* a1)
{
    ((BlockStateRoulette*)a1->mHost)->exeRoulette();
}
