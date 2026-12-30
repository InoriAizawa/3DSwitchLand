#include "Item/ItemStockPatapataWing.hpp"

#include "Item/ItemStockDirector.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::validateItemStockPatapataWing()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemStockDirector);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    ((ItemStockDirector*)(void*)iSceneObj)->validatePatapataWing();
}
