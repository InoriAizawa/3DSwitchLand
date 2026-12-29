#include "Player/PlayerFigureSuper.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

bool rp::isPlayerFigureSuper()
{
    s32 isSuper;
    if (rp::getPlayerFigure() == 0) {
        isSuper = 1;
    } else {
        isSuper = 0;
    }
    return isSuper;
}
