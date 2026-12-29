#include "Layout/WipeCurtain.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/BlockStateRouletteNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WipeCurtainNrvCloseResult.hpp"
#include "Library/Nerve/WipeCurtainNrvResultWait.hpp"
#include "MapObj/BlockQuestionFlying.hpp"
#include "MapObj/BlockStateRoulette.hpp"

bool WipeCurtain::isResultWait()
{
    return al::isNerve((al::LiveActor*)this, &sWipeCurtainNrvResultWait);
}

bool BlockStateRoulette::isEnd()
{
    return al::isNerve((al::LiveActor*)this, &sBlockStateRouletteNrvEnd);
}
