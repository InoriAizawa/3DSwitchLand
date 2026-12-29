#include "Demo/DemoAnimCamera.hpp"

#include "Library/Camera/AnimCamera.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraCreate.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::CameraTicket* rp::initDemoAnimCamera(const char* name, const char* archiveName, const char* animName, sead::Matrix34f* baseMtx, f32 stereovisionDistance, f32 stereovisionDepth, f32 nearClipDistance, f32 farClipDistance)
{
    sead::FormatFixedSafeString<64>* cameraName = new sead::FormatFixedSafeString<64>("%s_%s", name, animName);
    al::CameraTicket* cameraTicket = al::initCameraTicket(((sead::SafeString*)cameraName)->cstr(), 0, 4, NULL);
    al::createCamera(cameraTicket, "Anim", -1);
    al::Camera* camera_ = cameraTicket->mCamera;
    al::Resource* resource = al::findOrCreateResource(archiveName);
    sead::FormatFixedSafeString<256> fileName("%s.bcmdl", al::getBaseName(archiveName));
    al::setupResourceGraphicsFile(resource, fileName, NULL, false);
    ((al::AnimCamera*)camera_)->initAnim(resource, animName, baseMtx, stereovisionDistance, stereovisionDepth, nearClipDistance, farClipDistance);
    camera_->invalidateAngleParams();
    return cameraTicket;
}
