#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void Koopa::selectMovePointNearPlayer()
{
    s32 v2;
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    al::AreaObj* areaObj = rp::tryFindPlayerAreaObj(mAreaGroup);
    if (!areaObj) {
        v2 = -1;
    } else {
        v2 = al::getAreaObjArg0(areaObj);
    }
    mMovePointKeeper->selectNearestPoint(*vector3f, v2, 0, true);
}
