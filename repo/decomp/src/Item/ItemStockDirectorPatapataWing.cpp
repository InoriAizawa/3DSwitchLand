#include "Item/ItemStockDirectorPatapataWing.hpp"

#include "Item/ItemStockDirector.hpp"
#include "Layout/ButtonItemStock.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void ItemStockDirector::validatePatapataWing()
{
    mButton->mIsInvalidPatapataWing = false;
}

void rp::invalidateItemStockPatapataWing()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemStockDirector);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x8);
    field<u8>(field<s32>(iSceneObj, 0xC), 0x3D) = 1;
}
