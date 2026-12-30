#include "Library/Layout/LayoutProjection.hpp"

#include "Library/Layout/LayoutStereoCamera.hpp"
#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Types.hpp"

void rp::setLayoutProjection(al::LayoutKit* kit, s32 isLeftEye, s32 isWorldCamera)
{
    al::LayoutSystem* layoutSystem = kit->mLayoutSystem;
    al::LayoutStereoCamera* camera = isWorldCamera ? layoutSystem->mWorldCamera : layoutSystem->mUpperCamera;
    sead::Matrix44f projection;
    if (isLeftEye) {
        camera->calcLeftMatrix(&projection);
    } else {
        camera->calcRightMatrix(&projection);
    }
    layoutSystem->mDrawInfo->setProjectionMtx(projection);
}
