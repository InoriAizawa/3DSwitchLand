#include "Item/CoinRotateInWater.hpp"

#include "Library/Scene/ISceneObjTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

f32 rp::getCoinRotateYInWater()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CoinRotater);
    if (iSceneObj) iSceneObj = (al::ISceneObj*)((u8*)iSceneObj + -0x60);
    return field<f32>(iSceneObj, 0x98);
}
