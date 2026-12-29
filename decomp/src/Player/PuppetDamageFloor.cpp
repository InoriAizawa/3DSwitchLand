#include "Player/PuppetDamageFloor.hpp"

#include "Library/Camera/AnimCamera.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void rp::updatePuppetTouchDamageFloor(PlayerBindPuppet* puppet)
{
    puppet->updateTouchDamageFloor();
}

s32 rp::getDemoAnimCameraFrameMax(al::CameraTicket* ticket)
{
    return toInt(((al::AnimCamera*)ticket->mCamera)->getAnimFrameMax());
}

s32 al::getCameraInterpoleFrame(al::CameraTicket* ticket)
{
    al::Camera* camera = ticket->mCamera;
    if (camera) camera = (al::Camera*)camera->mInterpoleFrame;
    return (s32)camera;
}
