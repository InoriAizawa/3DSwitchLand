#include "Layout/GuideView3DEnable.hpp"

#include "Item/CoinCharger.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/GuideView3D.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void rp::enableGuideView3D()
{
    rp::getCommonLayoutHolder()->mGuideView3D->unk2D = 1;
}

void rp::startCoinCharger(s32 coinNum, bool isFixed, f32 x, f32 y, f32 z)
{
    sead::Vector3f coinPos;
    coinPos.x = x;
    coinPos.y = y;
    coinPos.z = z;
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_ItemDirector);
    ((CoinCharger*)field<s32>(iSceneObj, 0x4C))->start(coinPos, coinNum, isFixed);
}
