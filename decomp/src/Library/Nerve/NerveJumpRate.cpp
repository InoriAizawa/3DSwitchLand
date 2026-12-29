#include "Library/Nerve/NerveJumpRate.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/StockItem.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Types.hpp"

extern const char* sStockItemModelNames[6];

f32 al::calcNerveJumpRate(al::IUseNerve* user, s32 step)
{
    return al::easeByRate(al::calcNerveRate(user, step));
}

f32 al::easeByRate(f32 rate)
{
    f32 restRate = 1.0f - rate;
    return 1.0f - (1.5f + restRate * -0.5f) * restRate * restRate;
}

const char* rp::getStockItemModelName(StockItem item)
{
    return sPhotoFileNames[item + 11];
}
