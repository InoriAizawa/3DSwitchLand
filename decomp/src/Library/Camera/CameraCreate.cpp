#include "Library/Camera/CameraCreate.hpp"

#include "Item/Collider.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

al::Camera* al::createCamera(al::CameraTicket* ticket, const char* className, s32 interpoleFrame)
{
    const char* creatorName = className;
    void* creator = al::findCameraCreator(className);
    if (!creator) {
        creatorName = "Follow";
        creator = al::findCameraCreator(creatorName);
    }
    al::Camera* camera = (al::Camera*)((s32 (*)(s32))creator)((s32)creatorName);
    al::setCameraInterpoleFrame(camera, interpoleFrame);
    camera->setTargetPos(ticket->mId->mTrans);
    ticket->setCamera(camera);
    return camera;
}

al::Camera* al::getCurrentCamera()
{
    al::ISceneObj* director = al::getSceneObj(cSceneObjId_CameraDirector);
    s32 camera = field<s32>(field<s32>(director, 0x24), 0x0);
    if (camera != 0) {
        al::ISceneObj* cameraDirector = al::getSceneObj(cSceneObjId_CameraDirector);
        camera = field<s32>(field<s32>(field<s32>(cameraDirector, 0x24), 0x0), 0x4);
    }
    return (al::Camera*)camera;
}

f32 al::getColliderOffsetY(al::LiveActor* actor)
{
    return actor->mCollider->mOffsetY;
}
