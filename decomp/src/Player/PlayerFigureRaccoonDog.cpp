#include "Player/PlayerFigureRaccoonDog.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

bool rp::isPlayerFigureRaccoonDog()
{
    s32 isRaccoonDog;
    if (rp::getPlayerFigure() == 3) {
        isRaccoonDog = 1;
    } else {
        isRaccoonDog = 0;
    }
    return isRaccoonDog;
}
