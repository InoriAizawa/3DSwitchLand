#include "Item/ItemAppearKinokoSuper.hpp"

#include "Item/ItemDirectorInit.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::appearKinokoSuper(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 kinokoSuper = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getKinokoSuper(actor);
    if (kinokoSuper != 0) kinokoSuper += 0x60;
    vcall<void>(kinokoSuper, 0x0, (s32)&trans, (s32)&quat);
}

bool al::calcWaterSurfacePos(sead::Vector3f* outPos, const sead::Vector3f& pos, al::AreaObj* waterArea, f32 checkHeight)
{
    sead::Vector3f downOffset;
    sead::Vector3f endWork;
    sead::Vector3f upOffset;
    sead::Vector3f startPos;
    sead::Vector3f endPos;
    sead::Vector3f startWork;
    al::AreaObj* targetArea = waterArea;
    upOffset.x = 0.0f;
    upOffset.y = checkHeight;
    upOffset.z = 0.0f;
    startWork.setAdd(pos, upOffset);
    startPos = startWork;
    downOffset.x = 0.0f;
    downOffset.y = checkHeight;
    downOffset.z = 0.0f;
    endWork.setSub(pos, downOffset);
    endPos = endWork;
    if (!targetArea) targetArea = al::findAreaObj("WaterArea", endPos);
    s32 isFound = al::isInWater(startPos) - 1 & (s32)targetArea;
    if (isFound != 0) isFound = al::checkAreaObjArrowCollision(outPos, targetArea, startPos, endPos);
    return isFound;
}
