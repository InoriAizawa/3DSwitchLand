#include "Library/Sound/SoundListenerTargetCamera.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

f32 SoundListenerTargetCamera::getCameraFovyDegree()
{
    return al::getSceneCameraFovyDegree();
}

sead::Vector3f& SoundListenerTargetCamera::getCameraPos()
{
    return *al::getSceneCameraPos();
}

sead::Matrix34f* SoundListenerTargetCamera::getCameraViewMtx()
{
    return al::getSceneCameraViewMtxPtr();
}

sead::Vector3f& SoundListenerTargetCamera::getTargetPos()
{
    return getCameraPos();
}
