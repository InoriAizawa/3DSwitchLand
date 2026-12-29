#include "Library/Layout/LayoutCameraDistance.hpp"

#include "Enemy/StereoCamera.hpp"
#include "Types.hpp"

f32 al::getLayoutCameraDistance()
{
    return al::getSceneCameraDepthLevel();
}
