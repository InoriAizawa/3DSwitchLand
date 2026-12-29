#include "Library/Camera/CameraParamVision.hpp"

#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Nn/NngxCmdlist.hpp"

bool al::CameraParamVision::init(al::ByamlIter* iter)
{
    al::ByamlIter byamlIter;
    bool v2 = iter->tryGetIterByKey(&byamlIter, "VisionParam");
    if (v2) {
        byamlIter.tryGetFloatByKey(&mFovyDegree, "FovyDegree");
        byamlIter.tryGetFloatByKey(&mStereovisionDistance, "StereovisionDistance");
        byamlIter.tryGetFloatByKey(&mStereovisionDepth, "StereovisionDepth");
        byamlIter.tryGetFloatByKey(&mNearClipDistance, "NearClipDistacne");
        byamlIter.tryGetFloatByKey(&mFarClipDistance, "FarClipDistance");
        v2 = true;
    }
    return v2;
}
