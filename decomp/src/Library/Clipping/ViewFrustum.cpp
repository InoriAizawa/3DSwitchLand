#include "Library/Clipping/ViewFrustum.hpp"

#include "Layout/WipeRing.hpp"
#include "Library/Clipping/ViewFrustumIsInFrustum.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003A977C;
extern s32 data_003A9780;

// The frustum of one eye; the other eye's is its mirror image.
void al::ViewFrustum::setStereo(sead::Matrix34f* viewMtx, sead::Matrix44f* projectionMtx)
{
    sead::Matrix34f invViewMtx;
    sead::Vector3f eyeToCenter;
    sead::Vector3f eyePos;
    transposeMatrix(&invViewMtx, viewMtx);
    f32 x5 = -(viewMtx->m[0][3] * invViewMtx.m[0][0]) - invViewMtx.m[0][1] * viewMtx->m[1][3] - invViewMtx.m[0][2] * viewMtx->m[2][3];
    invViewMtx.m[0][3] = x5;
    f32 x6 = -(viewMtx->m[0][3] * invViewMtx.m[1][0]) - invViewMtx.m[1][1] * viewMtx->m[1][3] - invViewMtx.m[1][2] * viewMtx->m[2][3];
    invViewMtx.m[1][3] = x6;
    f32 x7 = -(viewMtx->m[0][3] * invViewMtx.m[2][0]) - invViewMtx.m[2][1] * viewMtx->m[1][3] - invViewMtx.m[2][2] * viewMtx->m[2][3];
    invViewMtx.m[2][3] = x7;
    eyePos.x = x5;
    eyePos.y = x6;
    eyePos.z = x7;
    eyeToCenter.setSub(mPosition, eyePos);
    mEyeOffset = eyeToCenter.x * mSideDir.x + eyeToCenter.y * mSideDir.y + eyeToCenter.z * mSideDir.z;
    f32 centerShift = projectionMtx->m[2];
    f32 tanX = mTanX;
    f32 tanLeft = tanX * (1.0f - centerShift);
    f32 tanRight = tanX * (centerShift + 1.0f);
    mEyeTanLeft = tanLeft;
    mEyeSecantLeft = __builtin_sqrtf(1.0f + tanLeft * tanLeft);
    mEyeTanRight = tanRight;
    mEyeSecantRight = __builtin_sqrtf(1.0f + tanRight * tanRight);
}

void al::ViewFrustum::setByCameraMtx(sead::Matrix34f* cameraMtx, f32 fovyDegree, f32 aspect, f32 near, f32 far)
{
    f32 x;
    mSideDir.x = cameraMtx->m[0][0];
    mSideDir.y = cameraMtx->m[1][0];
    mSideDir.z = cameraMtx->m[2][0];
    mUpDir.x = cameraMtx->m[0][1];
    mUpDir.y = cameraMtx->m[1][1];
    mUpDir.z = cameraMtx->m[2][1];
    mFrontDir.x = cameraMtx->m[0][2];
    mFrontDir.y = cameraMtx->m[1][2];
    mFrontDir.z = cameraMtx->m[2][2];
    mPosition.x = cameraMtx->m[0][3];
    mPosition.y = cameraMtx->m[1][3];
    mPosition.z = cameraMtx->m[2][3];
    x = tanF(fovyDegree * 0.5f * 0.017453292f);
    mTanY = x;
    mSecantY = __builtin_sqrtf(1.0f + x * x);
    mTanX = x * aspect;
    f32 x5 = __builtin_sqrtf(1.0f + x * aspect * (x * aspect));
    mSecantX = x5;
    mEyeSecantLeft = x5;
    mEyeOffset = 0.0f;
    mEyeTanLeft = x * aspect;
    mEyeTanRight = x * aspect;
    mEyeSecantRight = x5;
    mNear = near;
    mFar = far;
}

void al::LayoutKeeper::clearAnimStarted()
{
    void** ptrs = mPaneGroups.mPtrs;
    void** p = &ptrs[mPaneGroups.mPtrNum];
    s32 v = data_003A977C;
    s32 v2 = data_003A9780;
    while (ptrs != p) {
        s32 v3 = (s32)((u8*)*ptrs + (v2 >> 1));
        ((void (*)(s32, s32))((v2 & 1) == 0 ? v : field<s32>(field<s32>(v3, 0x0), v)))(v3, v3);
        ptrs = &ptrs[1];
    }
    al::LayoutAnimator* mainAnimator = mMainAnimator;
    if (mainAnimator) mainAnimator->mIsStarted = false;
}
