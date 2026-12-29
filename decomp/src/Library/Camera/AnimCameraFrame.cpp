#include "Library/Camera/AnimCameraFrame.hpp"

#include "Library/Camera/AnimCamera.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/Camera.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 al::AnimCamera::getAnimFrameMax()
{
    nw::gfx::AnimBinding* animBinding = mGfxCamera->mAnimBinding;
    return field<f32>(*animBinding->mAnimObjectsBegin, 0x48);
}

bool rp::isEndDemoAnimCamera(al::CameraTicket* ticket)
{
    s32 animBinding = field<s32>(field<s32>(ticket->mCamera, 0x50), 0x28);
    s32 animObject = field<s32>(field<s32>(animBinding, 0x1C), 0x0);
    return field<f32>(animObject, 0x48) <= field<f32>(animObject, 0x38) ? 1 : 0;
}
