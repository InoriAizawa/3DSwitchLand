#include "Player/PlayerFigureAfterGetItem.hpp"

#include "Player/PlayerFigure.hpp"
#include "Types.hpp"

void rp::calcFigureAfterGetItem(PlayerFigure* outFigure, s32 self, const PlayerFigure& itemFigure, const PlayerFigure& figure)
{
    *outFigure = sFigureAfterGetItem[itemFigure * 7 + figure];
}
