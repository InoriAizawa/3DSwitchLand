#include "Library/Camera/CameraLookDir.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

bool al::isMtpAnimPlaying(al::LiveActor* actor, const char* animName)
{
    return al::isEqualString(animName, actor->mModelKeeper->mModelCtr->mMtpAnim->getPlayingAnimName());
}

void al::calcCameraLookDir(sead::Vector3f* lookDir)
{
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit_ = al::getLiveActorKit();
    sead::Matrix34f* viewMtx = &liveActorKit_->mSceneCameraInfo->mLookAtCamera->mMatrix;
    f32 dirY = -viewMtx->m[2][1];
    f32 x2 = -viewMtx->m[2][2];
    lookDir->x = -viewMtx->m[2][0];
    lookDir->y = dirY;
    lookDir->z = x2;
}
