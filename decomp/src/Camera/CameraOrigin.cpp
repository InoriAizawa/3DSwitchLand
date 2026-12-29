#include "Camera/CameraOrigin.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::calcCameraOrigin(sead::Vector3f* origin, const sead::Vector3f& trans)
{
    *origin = *&sead::Vector3f::zero;
    al::AreaObj* areaObj = al::findAreaObj("CameraOriginArea", trans);
    if (areaObj) {
        origin->x = areaObj->mBaseMtx.m[0][3];
        origin->y = areaObj->mBaseMtx.m[1][3];
        origin->z = areaObj->mBaseMtx.m[2][3];
    }
}

f32 al::getCameraStereoLevel(al::LayoutCameraInfo* a1)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraDirector);
    return field<f32>(iSceneObj, 0x14);
}
