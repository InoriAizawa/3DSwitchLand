#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::EffectInfo::EffectInfo()
{
    mName = NULL;
    mResourceNum = 0;
    mResourceInfos = NULL;
    mDrawGroup = 0;
    mJointName = NULL;
    mPosOffset.x = 0.0f;
    mPosOffset.y = 0.0f;
    mPosOffset.z = 0.0f;
    mScale = 1.0f;
    mParticleScale = 1.0f;
    mEmitRatio = 1.0f;
    f32 g = sColorWhite.g;
    f32 b = sColorWhite.b;
    f32 a = sColorWhite.a;
    mColor.r = sColorWhite.r;
    mColor.g = g;
    mColor.b = b;
    mColor.a = a;
    mIsEmitIgnoreRotate = false;
    mIsEmitIgnoreScale = false;
    mIsDeleteAtClipping = false;
    mIsFollowPos = false;
    mIsFollowMtx = false;
    mIsNeedProgramInfo = false;
    mIsSetFollowPosPtr = false;
    field<u8>(this, 0x43) = 0;
    mIsDirectPos = false;
    mIsExistPosOffset = false;
    mIsExistColor = false;
    mActionNum = 0;
    mActionInfos = NULL;
}
