#include "Library/Rail/RailPointByaml.hpp"

#include "Library/LiveActor/ActionPadAndCameraInfo.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::tryGetRailPointHandleNext(sead::Vector3f* handle, const al::ByamlIter& pointIter)
{
    f32 pos[4];
    bool isExist = ((al::ByamlIter&)pointIter).tryGetFloatByKey((f32*)pos, "pnt2_x");
    if (isExist) {
        isExist = ((al::ByamlIter&)pointIter).tryGetFloatByKey(&pos[1], "pnt2_y");
        if (isExist) {
            isExist = ((al::ByamlIter&)pointIter).tryGetFloatByKey(&pos[2], "pnt2_z");
            if (isExist) {
                handle->x = pos[0];
                handle->y = pos[1];
                handle->z = pos[2];
                isExist = true;
            }
        }
    }
    return isExist;
}

bool al::tryGetRailPointHandlePrev(sead::Vector3f* handle, const al::ByamlIter& pointIter)
{
    f32 pos[4];
    bool isExist = ((al::ByamlIter&)pointIter).tryGetFloatByKey((f32*)pos, "pnt1_x");
    if (isExist) {
        isExist = ((al::ByamlIter&)pointIter).tryGetFloatByKey(&pos[1], "pnt1_y");
        if (isExist) {
            isExist = ((al::ByamlIter&)pointIter).tryGetFloatByKey(&pos[2], "pnt1_z");
            if (isExist) {
                handle->x = pos[0];
                handle->y = pos[1];
                handle->z = pos[2];
                isExist = true;
            }
        }
    }
    return isExist;
}

al::ActionPadAndCameraInfo::ActionPadAndCameraInfo()
{
    mActionName = NULL;
    mStartFrame = 0;
    mEndFrame = -1;
    mCameraShakeName = NULL;
    mCameraShakeNameMiddle = NULL;
    mCameraShakeNameFar = NULL;
    mDistanceNear = -1.0f;
    mDistanceFar = -1.0f;
    mDistanceInvalid = -1.0f;
    mIsActive = false;
    mIsInFrameRange = false;
    mLastShakeFrame = -1.0f;
}
