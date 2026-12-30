#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"
#include "Math/Vector.hpp"

al::ViewFrustum::ViewFrustum()
{
    mSideDir = *&sead::Vector3f::ex;
    mUpDir = *&sead::Vector3f::ey;
    mFrontDir = *&sead::Vector3f::ez;
    mPosition = *&sead::Vector3f::zero;
    mTanX = 0.3f;
    mSecantX = 1.04403f;
    mEyeTanLeft = 0.3f;
    mEyeSecantLeft = 1.04403f;
    mEyeTanRight = 0.3f;
    mEyeSecantRight = 1.04403f;
    mNear = 100.0f;
    mFar = 10000.0f;
    mTanY = 0.2f;
    mSecantY = 1.0098f;
    mEyeOffset = 0.0f;
}
