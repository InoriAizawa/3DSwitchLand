#include "Library/Sound/SoundPosition3DMtxPtr.hpp"

#include "Math/Vector.hpp"

void al::SoundPosition3DMtxPtr::update()
{
    sead::Matrix34f* mtxPtr = mMtxPtr;
    mTrans.x = mtxPtr->m[0][3];
    mTrans.y = mtxPtr->m[1][3];
    mTrans.z = mtxPtr->m[2][3];
}

al::SoundPosition3DMtxPtr::SoundPosition3DMtxPtr(sead::Matrix34f* mtxPtr)
{
    mMtxPtr = mtxPtr;
    mTrans.x = 0.0f;
    mTrans.y = 0.0f;
    mTrans.z = 0.0f;
}

sead::Matrix34f* al::SoundPosition3DMtxPtr::getMtxPtr()
{
    return mMtxPtr;
}

sead::Vector3f* al::SoundPosition3DMtxPtr::getTransPtr()
{
    return &mTrans;
}

sead::Matrix34f* al::SoundPosition3DMtxPtr::getMtx()
{
    return getMtxPtr();
}
