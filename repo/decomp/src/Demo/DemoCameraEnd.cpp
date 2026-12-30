#include "Demo/DemoCameraEnd.hpp"

#include "Demo/DemoCamera.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectMap.hpp"
#include "Library/Camera/AnimCameraFrame.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Player/PuppetDamageFloor.hpp"
#include "Types.hpp"

bool CourseSelectLayout::isTouched()
{
    return mMap->mDecidedIndex != -1 ? 1 : 0;
}

s32 CourseSelectLayout::getTouchedCourse()
{
    return mMap->mDecidedIndex;
}

bool DemoCamera::isCutEnd(s32 cut)
{
    al::CameraTicket* cutCameras = mCutCameras[cut];
    if (!cutCameras) return true;
    return rp::isEndDemoAnimCamera(cutCameras);
}

s32 DemoCamera::getCutFrameMax(s32 cut)
{
    al::CameraTicket* cutCameras = mCutCameras[cut];
    if (!cutCameras) return (s32)cutCameras;
    return rp::getDemoAnimCameraFrameMax(cutCameras);
}
