#include "Library/Camera/SceneCameraUpDir.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::getSceneCameraUpDir(sead::Vector3f* outDir)
{
    al::getLiveActorKit();
    copy<3>(outDir, (void*)al::getLiveActorKit()->mSceneCameraInfo->mLookAtCamera->mMatrix.m[2]);
}

// Only the distance across the direction of the actor's gravity.
f32 al::calcDistanceH(al::LiveActor* actor, const sead::Vector3f& position)
{
    sead::Vector3f horizontalDiff;
    sead::Vector3f vector;
    sead::Vector3f diff;
    vector.setSub(position, al::getTrans(actor));
    diff = vector;
    al::verticalizeVec(&horizontalDiff, al::getGravity(actor), diff);
    f32 x13 = horizontalDiff.x;
    f32 y = horizontalDiff.y;
    f32 z = horizontalDiff.z;
    return __builtin_sqrtf(x13 * x13 + y * y + z * z);
}
