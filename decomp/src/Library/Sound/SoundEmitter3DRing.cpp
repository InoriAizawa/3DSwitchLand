#include "Library/Sound/SoundEmitter3DRing.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Sound/SoundEmitter3D.hpp"
#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f* al::SoundEmitter3DRing::calcEmitPosition(const sead::Vector3f& listenerPosition)
{
    sead::Vector3f localListenerPos;
    transformVector(&localListenerPos, &mInvMtx, (sead::Vector3f*)&listenerPosition);
    f32 x5 = localListenerPos.x;
    f32 z = localListenerPos.z;
    f32 horizontalDistance = __builtin_sqrtf(x5 * x5 + z * z);
    bool isOnAxis = al::isNearZero(horizontalDistance, 0.001f);
    f32 radius = *mRadius;
    if (!isOnAxis) {
        f32 toRadiusRate = radius / horizontalDistance;
        mEmitPosition.x = x5 * toRadiusRate;
        mEmitPosition.y = 0.0f;
        mEmitPosition.z = z * toRadiusRate;
    } else {
        mEmitPosition.x = 0.0f;
        mEmitPosition.y = 0.0f;
        mEmitPosition.z = -radius;
    }
    al::SoundPosition3DMtx* mtxPosition = mMtxPosition;
    transformVector(&mEmitPosition, mtxPosition->getMtx(), &mEmitPosition);
    return &mEmitPosition;
}

void al::SoundEmitter3DRing::updateShape()
{
    al::SoundPosition3DMtx* mtxPosition = mMtxPosition;
    mtxPosition->update();
    al::SoundPosition3DMtx* mtxPosition2 = mMtxPosition;
    invertMatrix(&mInvMtx, mtxPosition2->getMtx());
}

void al::SoundEmitter3DRing::initShape()
{

}

al::SoundEmitter3DRing::SoundEmitter3DRing(al::SoundPosition3DMtx* position, f32* radius)
    : al::SoundEmitter3D("\202\122\202\143\203\212\203\223\203\117\211\271\214\271" /* ３Ｄリング音源 */, position)
{
    mMtxPosition = position;
    mRadius = radius;
    mEmitPosition.x = 0.0f;
    mEmitPosition.y = 0.0f;
    mEmitPosition.z = 0.0f;
    makeIdentity(&mInvMtx);
}
