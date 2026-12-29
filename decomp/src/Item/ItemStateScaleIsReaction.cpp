#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemStateScale.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ItemStateScaleNrvReaction.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool ItemStateScale::isReaction(s32 step)
{
    bool v = al::isNerve((al::LiveActor*)this, &sItemStateScaleNrvReaction);
    if (v) {
        if (step > 0) return al::isLessStep((al::IUseNerve*)this, step);
        v = true;
    }
    return v;
}
