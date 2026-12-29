#include "Library/Sound/SoundEmitter3DLine.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Sound/SoundEmitter3D.hpp"
#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

sead::Vector3f* al::SoundEmitter3DLine::calcEmitPosition(const sead::Vector3f& listenerPosition)
{
    sead::Vector3f toListener;
    al::SoundPosition3DMtx* mtxPosition = mMtxPosition;
    toListener.setSub(listenerPosition, *mtxPosition->getTrans());
    f32 distanceAlong = mDirection.x * toListener.x + mDirection.y * toListener.y + mDirection.z * toListener.z;
    if (!(distanceAlong <= 0.0f)) {
        if (!(mLength <= distanceAlong)) {
            al::SoundPosition3DMtx* mtxPosition2 = mMtxPosition;
            mEmitPosition.setMulAdd(distanceAlong, mDirection, *mtxPosition2->getTrans());
        } else {
            mEmitPosition = mEndPosition;
        }
    } else {
        al::SoundPosition3DMtx* mtxPosition3 = mMtxPosition;
        sead::Vector3f* trans11 = mtxPosition3->getTrans();
        mEmitPosition.x = trans11->x;
        mEmitPosition.y = trans11->y;
        mEmitPosition.z = trans11->z;
    }
    return &mEmitPosition;
}

void al::SoundEmitter3DLine::updateShape()
{
    al::SoundPosition3DMtx* mtxPosition = mMtxPosition;
    mtxPosition->update();
    al::SoundPosition3DMtx* mtxPosition2 = mMtxPosition;
    sead::Matrix34f* mtx = mtxPosition2->getMtx();
    rotateVector(&mDirection, mtx, mLineVector);
    al::SoundPosition3DMtx* mtxPosition3 = mMtxPosition;
    mEndPosition.setAdd(mDirection, *mtxPosition3->getTrans());
    al::normalize(&mDirection);
}

void al::SoundEmitter3DLine::initShape()
{
    sead::Vector3f* lineVector = mLineVector;
    f32 x = lineVector->x;
    f32 y = lineVector->y;
    f32 z = lineVector->z;
    mLength = __builtin_sqrtf(x * x + y * y + z * z);
}

al::SoundEmitter3DLine::SoundEmitter3DLine(al::SoundPosition3DMtx* position, sead::Vector3f* lineVector)
    : al::SoundEmitter3D("\202\122\202\143\220\374\211\271\214\271" /* ３Ｄ線音源 */, position)
{
    mMtxPosition = position;
    mLineVector = lineVector;
    mEmitPosition.x = 0.0f;
    mEmitPosition.y = 0.0f;
    mEmitPosition.z = 0.0f;
    mLength = 0.0f;
    mDirection.x = 0.0f;
    mDirection.y = 0.0f;
    mDirection.z = 0.0f;
    mEndPosition.x = 0.0f;
    mEndPosition.y = 0.0f;
    mEndPosition.z = 0.0f;
}
