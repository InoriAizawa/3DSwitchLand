#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

bool Koopa::isPlayerInMovePointRange()
{
    s32 v2;
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    if (movePointKeeper->findPointInRange(rp::getPlayerPos()) != -1) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}
