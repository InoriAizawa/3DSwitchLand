#include "Boss/PunpunBoomerangCatchable.hpp"

#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunBoomerangParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunBoomerangNrvBrake.hpp"
#include "Library/Nerve/PunpunBoomerangNrvReturn.hpp"
#include "Library/Nerve/PunpunBoomerangNrvSpin.hpp"
#include "Library/Nerve/PunpunBoomerangNrvStop.hpp"

bool PunpunBoomerang::isCatchable()
{
    bool isCatchable;
    if (!mFlags.mIsDead) {
        isCatchable = isThrown();
        if (!isCatchable) return isCatchable;
        if (!al::isNerve(this, &sPunpunBoomerangNrvSpin)) {
            isCatchable = true;
            return isCatchable;
        }
    }
    isCatchable = false;
    return isCatchable;
}

bool PunpunBoomerang::isThrown()
{
    bool isThrown;
    if (!al::isNerve(this, &sPunpunBoomerangNrvSpin) && !al::isNerve(this, &sPunpunBoomerangNrvBrake) && !al::isNerve(this, &sPunpunBoomerangNrvStop)) {
        isThrown = al::isNerve(this, &sPunpunBoomerangNrvReturn);
        if (!isThrown) return isThrown;
    }
    isThrown = true;
    return isThrown;
}
