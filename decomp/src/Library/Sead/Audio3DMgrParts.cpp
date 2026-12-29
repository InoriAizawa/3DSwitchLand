#include "Library/Nw/Sound3DManager.hpp"
#include "Library/Sead/Audio3DMgr.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

nw::snd::Sound3DListener::Sound3DListener()
{
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mInteriorSize = 1.0f;
    mMaxVolumeDistance = 1.0f;
    mUnitDistance = 1.0f;
    unk54 = 0;
    mUnitBiquadFilterValue = 0.5f;
    mMaxBiquadFilterValue = 1.0f;
    mIsVelocitySkipped = true;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mMatrix.m[2][3] = 0.0f;
    mMatrix.m[2][2] = 0.0f;
    mMatrix.m[2][1] = 0.0f;
    mMatrix.m[2][0] = 0.0f;
    mMatrix.m[1][3] = 0.0f;
    mMatrix.m[1][2] = 0.0f;
    mMatrix.m[1][1] = 0.0f;
    mMatrix.m[1][0] = 0.0f;
    mMatrix.m[0][3] = 0.0f;
    mMatrix.m[0][2] = 0.0f;
    mMatrix.m[0][1] = 0.0f;
    mMatrix.m[0][0] = 0.0f;
}

sead::Audio3DMgr::Audio3DMgr()
{
    unk4 = 0;
    unk8 = 0;
    mManager = NULL;
    mListener = NULL;
    mBuffer = NULL;
    mManager = new nw::snd::Sound3DManager();
    mListener = new nw::snd::Sound3DListener();
}
