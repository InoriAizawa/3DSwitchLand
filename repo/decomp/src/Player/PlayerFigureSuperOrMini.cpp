#include "Player/PlayerFigureSuperOrMini.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Player/PlayerFigureSuper.hpp"

bool rp::isPlayerFigureSuperOrMini()
{
    bool isSuperOrMini;
    if (!rp::isPlayerFigureSuper()) {
        isSuperOrMini = rp::isPlayerFigureMini();
        if (!isSuperOrMini) return isSuperOrMini;
    }
    isSuperOrMini = true;
    return isSuperOrMini;
}
