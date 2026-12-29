#include "Library/Sound/SoundEmitter3DRect.hpp"

#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Sound/SoundEmitter3D.hpp"
#include "Library/Sound/SoundEmitter3DLine.hpp"
#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f* al::SoundEmitter3DRect::calcEmitPosition(const sead::Vector3f& listenerPosition)
{
    transformVector(&mEmitPosition, &mInvMtx, (sead::Vector3f*)&listenerPosition);
    mEmitPosition.y = 0.0f;
    al::SoundRect* rect = mRect;
    f32 emitX = mEmitPosition.x;
    f32 limitX = rect->mMinX;
    if (!(limitX > emitX)) {
        limitX = rect->mMaxX;
        if (!(limitX < emitX)) goto L14;
    }
    mEmitPosition.x = limitX;
L14:;
    f32 limitZ = rect->mMinZ;
    f32 emitZ = mEmitPosition.z;
    if (!(limitZ > emitZ)) {
        limitZ = rect->mMaxZ;
        if (!(limitZ < emitZ)) goto L1E;
    }
    mEmitPosition.z = limitZ;
L1E:;
    al::SoundPosition3DMtx* mtxPosition = mMtxPosition;
    transformVector(&mEmitPosition, mtxPosition->getMtx(), &mEmitPosition);
    return &mEmitPosition;
}

void al::SoundEmitter3DRect::updateShape()
{
    al::SoundPosition3DMtx* mtxPosition = mMtxPosition;
    mtxPosition->update();
    al::SoundPosition3DMtx* mtxPosition2 = mMtxPosition;
    invertMatrix(&mInvMtx, mtxPosition2->getMtx());
}

void al::SoundEmitter3DRect::initShape()
{

}

al::SoundEmitter3DRect::SoundEmitter3DRect(al::SoundPosition3DMtx* position, al::SoundRect* rect)
    : al::SoundEmitter3D("\202\122\202\143\225\275\226\312\222\267\225\373\214\140\211\271\214\271" /* ３Ｄ平面長方形音源 */, position)
{
    mMtxPosition = position;
    mRect = rect;
    mEmitPosition.x = 0.0f;
    mEmitPosition.y = 0.0f;
    mEmitPosition.z = 0.0f;
    makeIdentity(&mInvMtx);
}
