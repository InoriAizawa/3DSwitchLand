#include "Library/Sound/SoundListenerTargetPlayer.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f& SoundListenerTargetPlayer::getCameraPos()
{
    return *al::getSceneCameraPos();
}

sead::Vector3f& SoundListenerTargetPlayer::getTargetPos()
{
    return rp::getPlayerPos();
}

f32 SoundListenerTargetPlayer::getCameraFovyDegree()
{
    return al::getSceneCameraFovyDegree();
}

sead::Matrix34f* SoundListenerTargetPlayer::getCameraViewMtx()
{
    return al::getSceneCameraViewMtxPtr();
}
