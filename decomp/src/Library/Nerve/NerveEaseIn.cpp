#include "Library/Nerve/NerveEaseIn.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Nerve/KickStoneStateHoleNrvFall.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Types.hpp"

f32 al::calcNerveEaseInValue(al::IUseNerve* user, s32 stepMax, f32 start, f32 end)
{
    return al::lerpValue(al::easeIn(al::calcNerveRate(user, stepMax)), start, end);
}
