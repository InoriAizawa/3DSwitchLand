#include "Boss/KoopaMovePointReturn.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointKind.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Enemy/RailPointList.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool Koopa::selectMovePointAtSwitch()
{
    s32 areaId;
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    KoopaSwitch* koopaSwitch = mParts->mSwitch;
    KoopaMovePoint* currentPoint = movePointKeeper->getCurrentPoint();
    KoopaMovePointKind kind = currentPoint->mKind;
    if (kind != cKoopaMovePointKind_Normal) {
        sead::Vector3f* vector3f = &al::getTrans(koopaSwitch);
        al::AreaObj* areaObj = al::tryFindAreaObj(mAreaGroup, *vector3f);
        if (!areaObj) {
            areaId = -1;
        } else {
            areaId = al::getAreaObjArg0(areaObj);
        }
        movePointKeeper->selectNextPoint(areaId, 0);
        kind = cKoopaMovePointKind_Opening;
    }
    return kind;
}
