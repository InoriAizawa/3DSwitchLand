#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionPartsKeeperOctree.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool al::ClippingActorInfo::isGroupClipping()
{
    return mGroupId >= 0 ? 1 : 0;
}

u32 al::getStrikeSphereInfoNum()
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    return liveActorKit->mCollisionDirector->mSphereHitInfoPool->mHitInfoNum;
}

void al::calcLightDirection(al::LightParam* light, sead::Vector3f* direction)
{
    sead::Matrix34f matrix;
    if (light->mIsCameraFollow) {
        invertMatrix(&matrix, al::getSceneCameraViewMtxPtr());
        matrix.m[0][3] = sead::Vector3f::zero.x;
        matrix.m[1][3] = sead::Vector3f::zero.y;
        matrix.m[2][3] = sead::Vector3f::zero.z;
        transformVector(direction, &matrix, direction);
    }
    if (al::isNearZero(*direction, 0.001f)) return;
    al::normalize(direction);
}
