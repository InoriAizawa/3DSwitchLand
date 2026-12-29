#include "Camera/ScreenRadius.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Library/Camera/SceneCameraFovy.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// True only if the whole sphere is on the screen.
bool rp::tryCalcScreenRadius(f32* screenRadius, const sead::Vector3f& trans, f32 radius)
{
    sead::Vector2f screenPos;
    s32 isInScreen;
    sead::Vector3f* cameraPos = al::getSceneCameraPos();
    f32 diffX = cameraPos->x - trans.x;
    f32 diffY = cameraPos->y - trans.y;
    f32 diffZ = cameraPos->z - trans.z;
    f32 projectedRadius = 240.0f / (tanF(al::getSceneCameraFovyDegree() * 0.017453292f) * __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ)) * radius;
    screenPos.x = 0.0f;
    screenPos.y = 0.0f;
    sead::Viewport* viewport = &al::getApplication()->mUpperViewport;
    sead::PerspectiveProjection* projection = al::getSceneProjection();
    al::getSceneLookAtCamera()->worldPosToScreenPos(&screenPos, trans, *projection, *viewport);
    f32 screenX = screenPos.x;
    if (screenX - projectedRadius >= -200.0f && screenX + projectedRadius <= 200.0f) {
        f32 screenY = screenPos.y;
        if (screenY - projectedRadius >= -120.0f && screenY + projectedRadius <= 120.0f) {
            *screenRadius = projectedRadius;
            isInScreen = 1;
            return isInScreen;
        }
    }
    isInScreen = 0;
    return isInScreen;
}
