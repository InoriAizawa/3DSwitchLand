#include "Camera/ActiveCamera.hpp"

#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

al::CameraTicket* al::getCurrentCameraTicket()
{
    al::ISceneObj* iSceneObj = al::getSceneObj(cSceneObjId_CameraDirector);
    return (al::CameraTicket*)field<s32>(field<s32>(iSceneObj, 0x24), 0x0);
}
