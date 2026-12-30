#include "Player/PlayerFigureRaccoonDogAny.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

bool rp::isPlayerFigureRaccoonDogOrSpecial()
{
    s32 isRaccoonDog;
    if (rp::getPlayerFigure() != 3 && rp::getPlayerFigure() != 5) {
        isRaccoonDog = 0;
    } else {
        isRaccoonDog = 1;
    }
    return isRaccoonDog;
}
