#include "Item/ItemKillByDeathArea.hpp"

#include "Layout/FileSelectFileUpdate.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"

bool rp::killItemByDeathArea(al::LiveActor* item)
{
    if (!al::killIfInDeathArea(item)) {
        if (!al::isCollided(item) || (!rp::isCollidedFloorCode2(item) && !rp::isCollidedFloorCode3(item))) return false;
        item->kill();
    }
    al::startHitReactionDisappear(item);
    return true;
}
