#include "Library/Sound/SoundPosition3DOffset.hpp"

#include "Library/Math/Matrix44AndVector.hpp"
#include "Math/Vector.hpp"

void al::SoundPosition3DOffset::update()
{
    transformVector(&mTrans, mMtxPtr, mOffset);
}

al::SoundPosition3DOffset::SoundPosition3DOffset(sead::Matrix34f* mtxPtr, sead::Vector3f* offset)
{
    mMtxPtr = mtxPtr;
    mOffset = offset;
    mTrans.x = 0.0f;
    mTrans.y = 0.0f;
    mTrans.z = 0.0f;
}

sead::Matrix34f* al::SoundPosition3DOffset::getMtxPtr()
{
    return mMtxPtr;
}

sead::Vector3f* al::SoundPosition3DOffset::getTransPtr()
{
    return &mTrans;
}

sead::Matrix34f* al::SoundPosition3DOffset::getMtx()
{
    return getMtxPtr();
}
