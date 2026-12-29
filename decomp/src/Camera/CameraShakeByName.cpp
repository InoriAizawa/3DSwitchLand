#include "Camera/CameraShakeByName.hpp"

#include "Camera/CameraShakeParam.hpp"
#include "Camera/CameraShaker.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::startCameraShakeByName(const char* name)
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraShaker);
    s32 i = 0;
    while (!al::isEqualString(sCameraShakeParams[i].mName, name)) {
        i++;
        if (i >= 6) return;
    }
    s32 step = field<s32>(iSceneObj, 0x8);
    if (step > 0) {
        s32 type = field<s32>(iSceneObj, 0x14);
        if (type <= i) {
            CameraShakeParam* cameraShakeParam = &sCameraShakeParams[type];
            if ((f32)step < (f32)(cameraShakeParam->mStepNum / cameraShakeParam->mWaveNum)) return;
        }
    }
    field<s32>(iSceneObj, 0x8) = 0;
    field<s32>(iSceneObj, 0x14) = i;
}
