#include "Player/PlayerActionTurn.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionTurn::isEnd()
{
    PlayerConst* playerConst = rp::getPlayerConst();
    s32 turnFrame = playerConst->getTurnFrame();
    return (u32)turnFrame <= (u32)mFrame ? 1 : 0;
}
