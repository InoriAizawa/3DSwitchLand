#include "Library/Layout/CameraAxes.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Camera/CameraOrigin.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/TanF.hpp"
#include "Library/Layout/LayoutStereoCamera.hpp"
#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/SinCosSample.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Application.hpp"
#include "Types.hpp"
#include <stdarg.h>

extern u8 data_003A99E0[];
extern bool sIsStereoConfigRead;
extern f32 sStereoEyeDistance;
extern f32 sStereoScreenDistance;
extern f32 sStereoScreenHeight;
extern f32 sStereoLimitParallax;

void al::LayoutStereoCamera::update()
{
    sead::Matrix44f projection;
    sead::Matrix34f viewMtx;
    f32 fovyDegree = mFovyDegree;
    f32 screenDistance = 120.0f / tanF(fovyDegree * 0.5f * 0.7111111f * 0.024543693f);
    f32 farDistance = screenDistance + 100.0f;
    nn::math::MTX44PerspectivePivot(&projection, 0, fovyDegree * 0.017453292f, 1.6666666f, screenDistance * farDistance / (farDistance + farDistance - screenDistance), farDistance);
    nn::math::MTX34LookAtOriginFromZ(&viewMtx, screenDistance);
    mStereoCamera.SetBaseFrustum(&projection);
    mStereoCamera.SetBaseCamera(&viewMtx);
    mStereoCamera.SetLimitParallax(10.0f);
    mStereoCamera.CalculateMatrices(&mProjectionLeft, &mViewLeft, &mProjectionRight, &mViewRight, screenDistance, 1.0f, 1);
}

void al::LayoutSystem::updateCameraInfo(al::LayoutCameraInfo* cameraInfo)
{
    sead::Vector3f cameraFront;
    sead::Vector3f toPlayerDir;
    sead::Matrix34f viewMtx;
    sead::Matrix44f projection;
    sead::Vector3f toPlayer;
    al::LayoutStereoCamera* layoutStereoCamera = mWorldCamera;
    if ((cameraInfo->mCameraPos.x != 0.0f || cameraInfo->mCameraPos.y != 0.0f || cameraInfo->mCameraPos.z != 0.0f) && (cameraInfo->mPlayerPos.x != 0.0f || cameraInfo->mPlayerPos.y != 0.0f || cameraInfo->mPlayerPos.z != 0.0f)) {
        f32 fovyDegree = cameraInfo->mFovyDegree;
        layoutStereoCamera->mFovyDegree = fovyDegree;
        f32 distance = cameraInfo->mDistance;
        f32 limitParallax = cameraInfo->mLimitParallax;
        f32 stereoLevel = cameraInfo->mStereoLevel;
        f32 x4 = 120.0f / tanF(fovyDegree * 0.5f * 0.7111111f * 0.024543693f);
        f32 diffX = cameraInfo->mCameraPos.x - cameraInfo->mPlayerPos.x;
        f32 diffY = cameraInfo->mCameraPos.y - cameraInfo->mPlayerPos.y;
        f32 diffZ = cameraInfo->mCameraPos.z - cameraInfo->mPlayerPos.z;
        toPlayer.setSub(cameraInfo->mPlayerPos, cameraInfo->mCameraPos);
        toPlayerDir = toPlayer;
        al::normalize(&toPlayerDir);
        cameraFront = cameraInfo->mCameraFrontDir;
        al::normalize(&cameraFront);
        f32 cosAngle = toPlayerDir.x * cameraFront.x + toPlayerDir.y * cameraFront.y + toPlayerDir.z * cameraFront.z;
        if (!(cosAngle > 0.0f)) cosAngle = -cosAngle;
        nn::math::MTX44PerspectivePivot(&projection, 0, fovyDegree * 0.017453292f, 1.6666666f, 100.0f, 30000.0f);
        nn::math::MTX34LookAtOriginFromZ(&viewMtx, x4);
        layoutStereoCamera->mStereoCamera.SetBaseFrustum(&projection);
        layoutStereoCamera->mStereoCamera.SetBaseCamera(&viewMtx);
        layoutStereoCamera->mStereoCamera.SetLimitParallax(limitParallax);
        layoutStereoCamera->mStereoCamera.CalculateMatrices(&layoutStereoCamera->mProjectionLeft, &layoutStereoCamera->mViewLeft, &layoutStereoCamera->mProjectionRight, &layoutStereoCamera->mViewRight, x4 * (distance / (cosAngle * __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ))), stereoLevel, 1);
    }
}

al::LayoutStereoCamera::LayoutStereoCamera()
{
    mFovyDegree = 45.0f;
    mStereoCamera.Initialize();
    if ((sIdentityMtx44Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx44Guard)) {
        sIdentityMtx44.m[0] = 1.0f;
        sIdentityMtx44.m[1] = 0.0f;
        sIdentityMtx44.m[2] = 0.0f;
        sIdentityMtx44.m[3] = 0.0f;
        sIdentityMtx44.m[4] = 0.0f;
        sIdentityMtx44.m[5] = 1.0f;
        sIdentityMtx44.m[6] = 0.0f;
        sIdentityMtx44.m[7] = 0.0f;
        sIdentityMtx44.m[8] = 0.0f;
        sIdentityMtx44.m[9] = 0.0f;
        sIdentityMtx44.m[10] = 1.0f;
        sIdentityMtx44.m[11] = 0.0f;
        sIdentityMtx44.m[12] = 0.0f;
        sIdentityMtx44.m[13] = 0.0f;
        sIdentityMtx44.m[14] = 0.0f;
        sIdentityMtx44.m[15] = 1.0f;
    }
    nn::math::MTX44Copy(&mProjectionLeft, &sIdentityMtx44);
    if ((sIdentityMtx44Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx44Guard)) {
        sIdentityMtx44.m[0] = 1.0f;
        sIdentityMtx44.m[1] = 0.0f;
        sIdentityMtx44.m[2] = 0.0f;
        sIdentityMtx44.m[3] = 0.0f;
        sIdentityMtx44.m[4] = 0.0f;
        sIdentityMtx44.m[5] = 1.0f;
        sIdentityMtx44.m[6] = 0.0f;
        sIdentityMtx44.m[7] = 0.0f;
        sIdentityMtx44.m[8] = 0.0f;
        sIdentityMtx44.m[9] = 0.0f;
        sIdentityMtx44.m[10] = 1.0f;
        sIdentityMtx44.m[11] = 0.0f;
        sIdentityMtx44.m[12] = 0.0f;
        sIdentityMtx44.m[13] = 0.0f;
        sIdentityMtx44.m[14] = 0.0f;
        sIdentityMtx44.m[15] = 1.0f;
    }
    nn::math::MTX44Copy(&mProjectionRight, &sIdentityMtx44);
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mViewLeft, &sIdentityMtx34);
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mViewRight, &sIdentityMtx34);
    update();
}

void nn::math::MTX44FrustumPivot(sead::Matrix44f* out, s32 pivot, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far)
{
    f32 m;
    s32 noPivot = 0;
    if (pivot != noPivot) noPivot = 4;
    f32 invWidth = 1.0f / (right - left);
    f32 invDepth = 1.0f / (far - near);
    f32 invHeight = 1.0f / (top - bottom);
    f32 nearDouble = near * 2.0f;
    out->m[1] = 0.0f;
    out->m[3] = 0.0f;
    out->m[4] = 0.0f;
    out->m[7] = 0.0f;
    out->m[8] = 0.0f;
    out->m[9] = 0.0f;
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[14] = -1.0f;
    out->m[15] = 0.0f;
    out->m[0] = nearDouble * invWidth;
    out->m[2] = (right + left) * invWidth;
    out->m[5] = nearDouble * invHeight;
    out->m[6] = (top + bottom) * invHeight;
    out->m[10] = far * invDepth;
    out->m[11] = far * near * invDepth;
    if (pivot != noPivot) {
        if (pivot != 2) {
            if (pivot != 3) {
                f32 x5 = -out->m[0];
                m = out->m[5];
                f32 m2 = out->m[6];
                f32 x6 = -out->m[2];
                out->m[0] = out->m[4];
                out->m[1] = m;
                out->m[2] = m2;
                out->m[4] = x5;
                out->m[5] = -0.0f;
                out->m[6] = x6;
                out->m[7] = -0.0f;
                return;
            }
            f32 x7 = -out->m[5];
            f32 x8 = -out->m[6];
            f32 m3 = out->m[0];
            f32 m4 = out->m[1];
            f32 m5 = out->m[2];
            out->m[0] = -0.0f;
            out->m[1] = x7;
            out->m[2] = x8;
            out->m[3] = -0.0f;
            out->m[4] = m3;
            out->m[5] = m4;
            out->m[6] = m5;
            return;
        }
        f32 x9 = -out->m[5];
        f32 x10 = -out->m[6];
        f32 x11 = -out->m[2];
        out->m[0] = -out->m[0];
        out->m[1] = -0.0f;
        out->m[2] = x11;
        out->m[3] = -0.0f;
        out->m[4] = -0.0f;
        out->m[5] = x9;
        out->m[6] = x10;
        out->m[7] = -0.0f;
    }
}

// Works out the eyes' matrices for a depth no greater than what the parallax limit allows.
void nn::ulcd::StereoCamera::CalculateMatrices(sead::Matrix44f* projLeft, sead::Matrix34f* viewLeft, sead::Matrix44f* projRight, sead::Matrix34f* viewRight, f32 depthLevel, f32 factor, s32 pivot)
{
    f32 halfEyeDistance;
    f32 zero_ = 0.0f;
    if (factor < zero_ || factor > 1.0f) nn::dbg::breakAsPanic();
    mDepthLevel = depthLevel;
    f32 near = mNear;
    f32 x2 = __builtin_fabsf(mTop - mBottom) * depthLevel / (near * sStereoScreenHeight) * mLimitParallax;
    f32 far = mFar;
    if (!(far > depthLevel)) {
        mHalfEyeDistance = zero_;
        halfEyeDistance = mHalfEyeDistance;
    } else {
        halfEyeDistance = far / (far - depthLevel) * x2;
        mHalfEyeDistance = halfEyeDistance;
    }
    f32 scaledHalfEyeDistance = halfEyeDistance * factor;
    mHalfEyeDistance = scaledHalfEyeDistance;
    if ((*(u8*)0x1FF81084) == 0) zero_ = (*(f32*)0x1FF81080);
    f32 x4 = zero_ * 0.5f * scaledHalfEyeDistance;
    mHalfEyeDistance = x4;
    f32 projLeftLeft = x4 * near / depthLevel + mLeft;
    f32 x6 = x4 * mNear / depthLevel + mRight;
    f32 projRightRight = mRight - mHalfEyeDistance * mNear / mDepthLevel;
    f32 projRightLeft = mLeft - mHalfEyeDistance * mNear / mDepthLevel;
    f32 bottom = mBottom;
    f32 top = mTop;
    f32 near2 = mNear;
    f32 far2 = mFar;
    f32 halfEyeDistance2 = mHalfEyeDistance;
    f32 leftEyeX = mPosition.x - mRightDir.x * halfEyeDistance2;
    f32 leftEyeY = mPosition.y - mRightDir.y * halfEyeDistance2;
    f32 leftEyeZ = mPosition.z - mRightDir.z * halfEyeDistance2;
    f32 leftAtX = leftEyeX + mTargetDir.x;
    f32 leftAtY = leftEyeY + mTargetDir.y;
    f32 leftAtZ = leftEyeZ + mTargetDir.z;
    f32 leftUpX = mUpDir.x;
    f32 leftUpY = mUpDir.y;
    f32 leftUpZ = mUpDir.z;
    f32 halfEyeDistance3 = mHalfEyeDistance;
    f32 rightEyeX = mPosition.x + mRightDir.x * halfEyeDistance3;
    f32 rightEyeY = mPosition.y + mRightDir.y * halfEyeDistance3;
    f32 rightEyeZ = mPosition.z + mRightDir.z * halfEyeDistance3;
    f32 rightAtX = rightEyeX + mTargetDir.x;
    f32 rightAtY = rightEyeY + mTargetDir.y;
    f32 rightAtZ = rightEyeZ + mTargetDir.z;
    f32 rightUpX = mUpDir.x;
    f32 rightUpY = mUpDir.y;
    f32 rightUpZ = mUpDir.z;
    f32 near3 = mNear;
    mNearClip = near3;
    mFarClip = mFar;
    mLevelWidth = __builtin_fabsf(mRight - mLeft) * (mDepthLevel / near3);
    nn::math::MTX44FrustumPivot(projLeft, pivot, projLeftLeft, x6, bottom, top, near2, far2);
    nn::math::MTX44FrustumPivot(projRight, pivot, projRightLeft, projRightRight, bottom, top, near2, far2);
    f32 leftBackX = leftEyeX - leftAtX;
    f32 leftBackY = leftEyeY - leftAtY;
    f32 leftBackZ = leftEyeZ - leftAtZ;
    f32 leftBackInv = 1.0f / __builtin_sqrtf(leftBackX * leftBackX + leftBackY * leftBackY + leftBackZ * leftBackZ);
    f32 leftSideX = leftUpY * (leftBackZ * leftBackInv) - leftUpZ * (leftBackY * leftBackInv);
    f32 leftSideY = leftUpZ * (leftBackX * leftBackInv) - leftUpX * (leftBackZ * leftBackInv);
    f32 leftSideZ = leftUpX * (leftBackY * leftBackInv) - leftUpY * (leftBackX * leftBackInv);
    f32 leftSideInv = 1.0f / __builtin_sqrtf(leftSideX * leftSideX + leftSideY * leftSideY + leftSideZ * leftSideZ);
    viewLeft->m[0][0] = leftSideX * leftSideInv;
    viewLeft->m[0][1] = leftSideY * leftSideInv;
    viewLeft->m[0][2] = leftSideZ * leftSideInv;
    f32 leftNewUpX = leftBackY * leftBackInv * (leftSideZ * leftSideInv) - leftBackZ * leftBackInv * (leftSideY * leftSideInv);
    f32 leftNewUpY = leftBackZ * leftBackInv * (leftSideX * leftSideInv) - leftBackX * leftBackInv * (leftSideZ * leftSideInv);
    f32 leftNewUpZ = leftBackX * leftBackInv * (leftSideY * leftSideInv) - leftBackY * leftBackInv * (leftSideX * leftSideInv);
    viewLeft->m[1][0] = leftNewUpX;
    viewLeft->m[1][1] = leftNewUpY;
    viewLeft->m[1][2] = leftNewUpZ;
    viewLeft->m[2][0] = leftBackX * leftBackInv;
    viewLeft->m[2][1] = leftBackY * leftBackInv;
    viewLeft->m[2][2] = leftBackZ * leftBackInv;
    viewLeft->m[0][3] = -(leftEyeZ * (leftSideZ * leftSideInv) + (leftEyeX * (leftSideX * leftSideInv) + leftEyeY * (leftSideY * leftSideInv)));
    viewLeft->m[1][3] = -(leftEyeZ * leftNewUpZ + (leftEyeX * leftNewUpX + leftEyeY * leftNewUpY));
    viewLeft->m[2][3] = -(leftEyeZ * (leftBackZ * leftBackInv) + (leftEyeX * (leftBackX * leftBackInv) + leftEyeY * (leftBackY * leftBackInv)));
    f32 rightBackX = rightEyeX - rightAtX;
    f32 rightBackY = rightEyeY - rightAtY;
    f32 rightBackZ = rightEyeZ - rightAtZ;
    f32 rightBackInv = 1.0f / __builtin_sqrtf(rightBackX * rightBackX + rightBackY * rightBackY + rightBackZ * rightBackZ);
    f32 rightSideX = rightUpY * (rightBackZ * rightBackInv) - rightUpZ * (rightBackY * rightBackInv);
    f32 rightSideY = rightUpZ * (rightBackX * rightBackInv) - rightUpX * (rightBackZ * rightBackInv);
    f32 rightSideZ = rightUpX * (rightBackY * rightBackInv) - rightUpY * (rightBackX * rightBackInv);
    f32 rightSideInv = 1.0f / __builtin_sqrtf(rightSideX * rightSideX + rightSideY * rightSideY + rightSideZ * rightSideZ);
    viewRight->m[0][0] = rightSideX * rightSideInv;
    viewRight->m[0][1] = rightSideY * rightSideInv;
    viewRight->m[0][2] = rightSideZ * rightSideInv;
    f32 rightNewUpX = rightBackY * rightBackInv * (rightSideZ * rightSideInv) - rightBackZ * rightBackInv * (rightSideY * rightSideInv);
    f32 rightNewUpY = rightBackZ * rightBackInv * (rightSideX * rightSideInv) - rightBackX * rightBackInv * (rightSideZ * rightSideInv);
    f32 rightNewUpZ = rightBackX * rightBackInv * (rightSideY * rightSideInv) - rightBackY * rightBackInv * (rightSideX * rightSideInv);
    viewRight->m[1][0] = rightNewUpX;
    viewRight->m[1][1] = rightNewUpY;
    viewRight->m[1][2] = rightNewUpZ;
    viewRight->m[2][0] = rightBackX * rightBackInv;
    viewRight->m[2][1] = rightBackY * rightBackInv;
    viewRight->m[2][2] = rightBackZ * rightBackInv;
    viewRight->m[0][3] = -(rightEyeZ * (rightSideZ * rightSideInv) + (rightEyeX * (rightSideX * rightSideInv) + rightEyeY * (rightSideY * rightSideInv)));
    viewRight->m[1][3] = -(rightEyeZ * rightNewUpZ + (rightEyeX * rightNewUpX + rightEyeY * rightNewUpY));
    viewRight->m[2][3] = -(rightEyeX * (rightBackX * rightBackInv) + rightEyeY * (rightBackY * rightBackInv) + rightEyeZ * (rightBackZ * rightBackInv));
}

void sead::StereoCamera::setLimitParallax(f32 limitParallax)
{
    mStereoCamera.SetLimitParallax(limitParallax);
}

void nn::ulcd::StereoCamera::SetLimitParallax(f32 limitParallax)
{
    if (limitParallax < 0.0f) nn::dbg::breakAsPanic();
    mLimitParallax = limitParallax;
}

void nn::ulcd::StereoCamera::SetBaseCamera(sead::Matrix34f* view)
{
    nn::ulcd::CameraAxes cameraAxes;
    nn::ulcd::CalcPoseFromViewMatrix(view, &mPosition, &cameraAxes);
    mRightDir = cameraAxes.mRightDir;
    mUpDir = cameraAxes.mUpDir;
    mTargetDir = cameraAxes.mTargetDir;
}

void nn::math::MTX44PerspectivePivot(sead::Matrix44f* out, s32 pivot, f32 fovy, f32 aspect, f32 near, f32 far)
{
    f32 sinHalf;
    s32 cosHalf[2];
    f32 m;
    nw::math::SinCosFIdx(&sinHalf, (f32*)cosHalf, fovy * 0.5f * 40.743664f);
    s32 noPivot = 0;
    f32 cotHalf = field<f32>(cosHalf, 0x0) / sinHalf;
    if (pivot != noPivot) noPivot = 4;
    out->m[14] = -1.0f;
    out->m[1] = 0.0f;
    out->m[2] = 0.0f;
    out->m[3] = 0.0f;
    out->m[4] = 0.0f;
    out->m[6] = 0.0f;
    out->m[7] = 0.0f;
    out->m[8] = 0.0f;
    f32 invDepth = 1.0f / (far - near);
    out->m[9] = 0.0f;
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[15] = 0.0f;
    out->m[5] = cotHalf;
    f32 scaleX = cotHalf / aspect;
    out->m[0] = scaleX;
    out->m[10] = far * invDepth;
    out->m[11] = far * near * invDepth;
    if (pivot != noPivot) {
        if (pivot == 2) {
            out->m[0] = -scaleX;
            out->m[1] = -0.0f;
            out->m[2] = -0.0f;
            out->m[3] = -0.0f;
            out->m[4] = -0.0f;
            out->m[5] = -cotHalf;
            out->m[6] = -0.0f;
        } else {
            if (pivot == 3) {
                m = out->m[1];
                out->m[0] = -0.0f;
                out->m[1] = -cotHalf;
                out->m[2] = -0.0f;
                out->m[3] = -0.0f;
                out->m[4] = scaleX;
                out->m[5] = m;
                return;
            }
            f32 m2 = out->m[4];
            out->m[4] = -scaleX;
            out->m[5] = -0.0f;
            out->m[6] = -0.0f;
            out->m[0] = m2;
            out->m[1] = cotHalf;
        }
        out->m[7] = -0.0f;
    }
}

f32 nn::math::CosFIdx(f32 index)
{
    f32 absIndex = __builtin_fabsf(index);
    while (absIndex >= 65536.0f) {
        absIndex -= 65536.0f;
    }
    nw::math::SinCosSample* sample = &sNwSinCosTable[(u8)(u16)toUInt(absIndex)];
    return sample->mCos + (absIndex - (f32)(u32)(u16)toUInt(absIndex)) * sample->mCosDelta;
}

s32 nn::nstd::TSNPrintf(const char* buffer, s32 size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    s32 length = nn::nstd::TVSNPrintf(buffer, size, format, *(void**)&args);
    va_end(args);
    return length;
}

void sead::StereoCamera::initialize()
{
    mStereoCamera.Initialize();
}

void nn::ulcd::StereoCamera::Initialize()
{
    if (!sIsStereoConfigRead) {
        nn::cfg::initialize();
        s32 v3 = nn::cfg::ipcGetConfigInfoBlk2((void*)&sStereoEyeDistance, 32, 0x50005);
        if ((s32)((u32)v3 >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(v3, (const char*)data_003A99E0, 0, (const char*)data_003A99E0);
            nn::dbg::Break(0);
        }
        nn::cfg::finalize();
        sIsStereoConfigRead = true;
    }
    mLimitParallax = sStereoLimitParallax;
    mLevelWidth = 0.0f;
    mDepthLevel = 0.0f;
    mNearClip = 0.0f;
    mFarClip = 0.0f;
    mHalfEyeDistance = 0.0f;
    mLeft = 0.0f;
    mRight = 0.0f;
    mBottom = 0.0f;
    mTop = 0.0f;
    mNear = 0.0f;
    mFar = 0.0f;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mRightDir.x = 0.0f;
    mRightDir.y = 0.0f;
    mRightDir.z = 0.0f;
    mUpDir.x = 0.0f;
    mUpDir.y = 0.0f;
    mUpDir.z = 0.0f;
    mTargetDir.x = 0.0f;
    mTargetDir.y = 0.0f;
    mTargetDir.z = 0.0f;
}

void nn::ulcd::StereoCamera::SetBaseFrustum(sead::Matrix44f* projection)
{
    mNear = projection->m[11] / projection->m[10];
    mFar = projection->m[11] / (projection->m[10] - 1.0f);
    f32 scaleX = projection->m[11] / (projection->m[0] * projection->m[10]);
    mLeft = (projection->m[2] - 1.0f) * scaleX;
    mRight = (projection->m[2] + 1.0f) * scaleX;
    f32 scaleY = projection->m[11] / (projection->m[5] * projection->m[10]);
    mTop = (projection->m[6] + 1.0f) * scaleY;
    mBottom = (projection->m[6] - 1.0f) * scaleY;
}

void nn::ulcd::StereoCamera::SetBaseFrustum(f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far)
{
    mLeft = left;
    mRight = right;
    mBottom = bottom;
    mTop = top;
    mNear = near;
    mFar = far;
}

// Works out the eyes' matrices for the real size of the screen.
void nn::ulcd::StereoCamera::CalculateMatricesReal(sead::Matrix44f* projLeft, sead::Matrix34f* viewLeft, sead::Matrix44f* projRight, sead::Matrix34f* viewRight, f32 depthLevel, f32 factor, s32 pivot)
{
    f32 zero_ = 0.0f;
    if (factor < zero_ || factor > 1.0f) nn::dbg::breakAsPanic();
    f32 right = mRight;
    f32 left = mLeft;
    f32 near = mNear;
    f32 top = mTop;
    f32 levelRate = depthLevel / near;
    f32 bottom = mBottom;
    f32 nearHeight = __builtin_fabsf(top - bottom);
    f32 worldPerScreen = nearHeight * levelRate / sStereoScreenHeight;
    f32 viewerDistance = sStereoScreenDistance * worldPerScreen;
    mDepthLevel = viewerDistance;
    f32 clipNear = viewerDistance - (depthLevel - near);
    f32 clipFar = viewerDistance + (mFar - depthLevel);
    if (clipNear <= zero_) clipNear = viewerDistance * 0.01f;
    f32 clipRate = clipNear / viewerDistance;
    if (clipFar <= clipNear) clipFar = clipNear * 2.0f;
    f32 nearScale = nearHeight * levelRate * clipRate / nearHeight;
    f32 eyeDistance = sStereoEyeDistance * worldPerScreen * factor;
    mHalfEyeDistance = eyeDistance;
    if ((*(u8*)0x1FF81084) == 0) zero_ = (*(f32*)0x1FF81080);
    f32 sliderHalfEyeDistance = zero_ * 0.5f * eyeDistance;
    mHalfEyeDistance = sliderHalfEyeDistance;
    f32 eyeShift = sliderHalfEyeDistance * clipNear / viewerDistance;
    f32 x13 = right * nearScale - mHalfEyeDistance * clipNear / mDepthLevel;
    f32 projRightLeft = left * nearScale - mHalfEyeDistance * clipNear / mDepthLevel;
    f32 moveBackDistance = mDepthLevel - depthLevel;
    f32 viewerX = mPosition.x - mTargetDir.x * moveBackDistance;
    f32 viewerY = mPosition.y - mTargetDir.y * moveBackDistance;
    f32 viewerZ = mPosition.z - mTargetDir.z * moveBackDistance;
    f32 halfEyeDistance = mHalfEyeDistance;
    f32 leftEyeX = viewerX - mRightDir.x * halfEyeDistance;
    f32 leftEyeY = viewerY - mRightDir.y * halfEyeDistance;
    f32 leftEyeZ = viewerZ - mRightDir.z * halfEyeDistance;
    f32 leftAtX = leftEyeX + mTargetDir.x;
    f32 leftAtY = leftEyeY + mTargetDir.y;
    f32 leftAtZ = leftEyeZ + mTargetDir.z;
    f32 leftUpX = mUpDir.x;
    f32 leftUpY = mUpDir.y;
    f32 leftUpZ = mUpDir.z;
    f32 halfEyeDistance2 = mHalfEyeDistance;
    f32 rightEyeX = viewerX + mRightDir.x * halfEyeDistance2;
    f32 rightEyeY = viewerY + mRightDir.y * halfEyeDistance2;
    f32 rightEyeZ = viewerZ + mRightDir.z * halfEyeDistance2;
    f32 rightAtX = rightEyeX + mTargetDir.x;
    f32 rightAtY = rightEyeY + mTargetDir.y;
    f32 rightAtZ = rightEyeZ + mTargetDir.z;
    f32 rightUpX = mUpDir.x;
    f32 rightUpY = mUpDir.y;
    f32 rightUpZ = mUpDir.z;
    mNearClip = clipNear;
    mFarClip = clipFar;
    mLevelWidth = mDepthLevel / clipNear * (__builtin_fabsf(right - left) * levelRate * clipRate);
    nn::math::MTX44FrustumPivot(projLeft, pivot, eyeShift + left * nearScale, eyeShift + right * nearScale, bottom * nearScale, top * nearScale, clipNear, clipFar);
    nn::math::MTX44FrustumPivot(projRight, pivot, projRightLeft, x13, bottom * nearScale, top * nearScale, clipNear, clipFar);
    f32 leftBackX = leftEyeX - leftAtX;
    f32 leftBackY = leftEyeY - leftAtY;
    f32 leftBackZ = leftEyeZ - leftAtZ;
    f32 leftBackInv = 1.0f / __builtin_sqrtf(leftBackX * leftBackX + leftBackY * leftBackY + leftBackZ * leftBackZ);
    f32 leftSideX = leftUpY * (leftBackZ * leftBackInv) - leftUpZ * (leftBackY * leftBackInv);
    f32 leftSideY = leftUpZ * (leftBackX * leftBackInv) - leftUpX * (leftBackZ * leftBackInv);
    f32 leftSideZ = leftUpX * (leftBackY * leftBackInv) - leftUpY * (leftBackX * leftBackInv);
    f32 leftSideInv = 1.0f / __builtin_sqrtf(leftSideX * leftSideX + leftSideY * leftSideY + leftSideZ * leftSideZ);
    viewLeft->m[0][0] = leftSideX * leftSideInv;
    viewLeft->m[0][1] = leftSideY * leftSideInv;
    viewLeft->m[0][2] = leftSideZ * leftSideInv;
    f32 leftNewUpX = leftBackY * leftBackInv * (leftSideZ * leftSideInv) - leftBackZ * leftBackInv * (leftSideY * leftSideInv);
    f32 leftNewUpY = leftBackZ * leftBackInv * (leftSideX * leftSideInv) - leftBackX * leftBackInv * (leftSideZ * leftSideInv);
    f32 leftNewUpZ = leftBackX * leftBackInv * (leftSideY * leftSideInv) - leftBackY * leftBackInv * (leftSideX * leftSideInv);
    viewLeft->m[1][0] = leftNewUpX;
    viewLeft->m[1][1] = leftNewUpY;
    viewLeft->m[1][2] = leftNewUpZ;
    viewLeft->m[2][0] = leftBackX * leftBackInv;
    viewLeft->m[2][1] = leftBackY * leftBackInv;
    viewLeft->m[2][2] = leftBackZ * leftBackInv;
    viewLeft->m[0][3] = -(leftEyeZ * (leftSideZ * leftSideInv) + (leftEyeX * (leftSideX * leftSideInv) + leftEyeY * (leftSideY * leftSideInv)));
    viewLeft->m[1][3] = -(leftEyeZ * leftNewUpZ + (leftEyeX * leftNewUpX + leftEyeY * leftNewUpY));
    viewLeft->m[2][3] = -(leftEyeZ * (leftBackZ * leftBackInv) + (leftEyeX * (leftBackX * leftBackInv) + leftEyeY * (leftBackY * leftBackInv)));
    f32 rightBackX = rightEyeX - rightAtX;
    f32 rightBackY = rightEyeY - rightAtY;
    f32 rightBackZ = rightEyeZ - rightAtZ;
    f32 rightBackInv = 1.0f / __builtin_sqrtf(rightBackX * rightBackX + rightBackY * rightBackY + rightBackZ * rightBackZ);
    f32 rightSideX = rightUpY * (rightBackZ * rightBackInv) - rightUpZ * (rightBackY * rightBackInv);
    f32 rightSideY = rightUpZ * (rightBackX * rightBackInv) - rightUpX * (rightBackZ * rightBackInv);
    f32 rightSideZ = rightUpX * (rightBackY * rightBackInv) - rightUpY * (rightBackX * rightBackInv);
    f32 rightSideInv = 1.0f / __builtin_sqrtf(rightSideX * rightSideX + rightSideY * rightSideY + rightSideZ * rightSideZ);
    viewRight->m[0][0] = rightSideX * rightSideInv;
    viewRight->m[0][1] = rightSideY * rightSideInv;
    viewRight->m[0][2] = rightSideZ * rightSideInv;
    f32 rightNewUpX = rightBackY * rightBackInv * (rightSideZ * rightSideInv) - rightBackZ * rightBackInv * (rightSideY * rightSideInv);
    f32 rightNewUpY = rightBackZ * rightBackInv * (rightSideX * rightSideInv) - rightBackX * rightBackInv * (rightSideZ * rightSideInv);
    f32 rightNewUpZ = rightBackX * rightBackInv * (rightSideY * rightSideInv) - rightBackY * rightBackInv * (rightSideX * rightSideInv);
    viewRight->m[1][0] = rightNewUpX;
    viewRight->m[1][1] = rightNewUpY;
    viewRight->m[1][2] = rightNewUpZ;
    viewRight->m[2][0] = rightBackX * rightBackInv;
    viewRight->m[2][1] = rightBackY * rightBackInv;
    viewRight->m[2][2] = rightBackZ * rightBackInv;
    viewRight->m[0][3] = -(rightEyeZ * (rightSideZ * rightSideInv) + (rightEyeX * (rightSideX * rightSideInv) + rightEyeY * (rightSideY * rightSideInv)));
    viewRight->m[1][3] = -(rightEyeZ * rightNewUpZ + (rightEyeX * rightNewUpX + rightEyeY * rightNewUpY));
    viewRight->m[2][3] = -(rightEyeZ * (rightBackZ * rightBackInv) + (rightEyeX * (rightBackX * rightBackInv) + rightEyeY * (rightBackY * rightBackInv)));
}

nn::ulcd::StereoCamera::StereoCamera()
{
    mDepthLevel = 0.0f;
    mHalfEyeDistance = 0.0f;
}

void nn::ulcd::CalcPoseFromViewMatrix(sead::Matrix34f* view, sead::Vector3f* position, nn::ulcd::CameraAxes* axes)
{
    sead::Matrix34f cameraMtx;
    nn::math::MTX34Inverse(&cameraMtx, view);
    position->x = cameraMtx.m[0][3];
    position->y = cameraMtx.m[1][3];
    position->z = cameraMtx.m[2][3];
    f32 rightX = cameraMtx.m[0][0];
    axes->mRightDir.x = rightX;
    f32 rightY = cameraMtx.m[1][0];
    axes->mRightDir.y = rightY;
    f32 rightZ = cameraMtx.m[2][0];
    axes->mRightDir.z = rightZ;
    f32 upX = cameraMtx.m[0][1];
    axes->mUpDir.x = upX;
    f32 upY = cameraMtx.m[1][1];
    axes->mUpDir.y = upY;
    f32 upZ = cameraMtx.m[2][1];
    axes->mUpDir.z = upZ;
    axes->mTargetDir.x = -cameraMtx.m[0][2];
    axes->mTargetDir.y = -cameraMtx.m[1][2];
    axes->mTargetDir.z = -cameraMtx.m[2][2];
    f32 rightInv = 1.0f / __builtin_sqrtf(rightX * rightX + rightY * rightY + rightZ * rightZ);
    axes->mRightDir.x = rightX * rightInv;
    axes->mRightDir.y = rightY * rightInv;
    axes->mRightDir.z = rightZ * rightInv;
    f32 upInv = 1.0f / __builtin_sqrtf(upX * upX + upY * upY + upZ * upZ);
    axes->mUpDir.x = upX * upInv;
    axes->mUpDir.y = upY * upInv;
    axes->mUpDir.z = upZ * upInv;
    f32 x7 = axes->mTargetDir.x;
    f32 targetY = axes->mTargetDir.y;
    f32 targetZ = axes->mTargetDir.z;
    f32 targetInv = 1.0f / __builtin_sqrtf(x7 * x7 + targetY * targetY + targetZ * targetZ);
    axes->mTargetDir.x = x7 * targetInv;
    axes->mTargetDir.y = targetY * targetInv;
    axes->mTargetDir.z = targetZ * targetInv;
}

// The view matrix of a camera at (0, 0, distance) that looks at the origin.
void nn::math::MTX34LookAtOriginFromZ(sead::Matrix34f* out, f32 distance)
{
    f32 backLength = distance - 0.0f;
    f32 backInv = 1.0f / __builtin_sqrtf(0.0f + backLength * backLength);
    f32 backX = 0.0f * backInv;
    f32 x4 = 0.0f * backX;
    out->m[2][0] = backX;
    out->m[2][1] = backX;
    out->m[2][2] = backLength * backInv;
    f32 x5 = 1.0f * (backLength * backInv) - 0.0f * backX;
    f32 x6 = x4 - 1.0f * backX;
    f32 sideY = x4 - 0.0f * (backLength * backInv);
    f32 sideInv = 1.0f / __builtin_sqrtf(x5 * x5 + sideY * sideY + x6 * x6);
    out->m[0][0] = x5 * sideInv;
    out->m[0][1] = sideY * sideInv;
    out->m[0][2] = x6 * sideInv;
    f32 upX = backX * (x6 * sideInv) - backLength * backInv * (sideY * sideInv);
    f32 upY = backLength * backInv * (x5 * sideInv) - backX * (x6 * sideInv);
    f32 upZ = backX * (sideY * sideInv) - backX * (x5 * sideInv);
    out->m[1][0] = upX;
    out->m[2][3] = -(x4 + 0.0f * backX + distance * (backLength * backInv));
    out->m[1][1] = upY;
    out->m[1][2] = upZ;
    out->m[0][3] = -(0.0f * (x5 * sideInv) + 0.0f * (sideY * sideInv) + distance * (x6 * sideInv));
    out->m[1][3] = -(0.0f * upX + 0.0f * upY + distance * upZ);
}

s32 nn::nstd::TVSNPrintf(const char* buffer, s32 size, const char* format, void* args)
{
    s32 prefix[1];
    s32 digits[6];
    s32 valueLow;
    s32 flagChar;
    const char* newOutPos;
    s32 widthChar;
    const char* newOutPos2;
    const char* specLength;
    const char* specCopyNum;
    s32 precisionChar;
    const char* formatPos = format;
    void* argPos = args;
    const char* outPos = buffer;
    s32 restSize = size;
    if (*format != 0) {
        do {
            s32 formatChar = (s8)*formatPos;
            if (formatChar == 0x25) {
                s32 base = 0xA;
                s32 flags = 0;
                s32 precision = -1;
                const char* specStart = formatPos;
                s32 width = flags;
                s32 hexLetterOffset = 0x57;
                for (;;) {
                    flagChar = (s8)formatPos[1];
                    formatPos = &formatPos[1];
                    if (flagChar != 32) {
                        if (flagChar != 0x2B) {
                            if (flagChar == 0x2D) {
                                flags |= 8;
                                continue;
                            }
                            if (flagChar != 0x30) break;
                            flags |= 16;
                            continue;
                        }
                        if (formatPos[-1] == 32) {
                            flags |= 2;
                            continue;
                        }
                    L3E:;
                        if ((u32)((s8)*formatPos - 0x30) <= 9) {
                            do {
                                width = width * 0xA + (s8)*formatPos - 0x30;
                                widthChar = (s8)formatPos[1];
                                formatPos = &formatPos[1];
                            } while ((u32)(widthChar - 0x30) <= 9);
                        }
                    L4D:;
                        if (*formatPos == 0x2E) {
                            s32 precisionStartChar = (s8)formatPos[1];
                            formatPos = &formatPos[1];
                            precision = 0;
                            if (precisionStartChar != 0x2A) {
                                if ((u32)(precisionStartChar - 0x30) <= 9) {
                                    do {
                                        precision = (s8)*formatPos + precision * 0xA - 0x30;
                                        precisionChar = (s8)formatPos[1];
                                        formatPos = &formatPos[1];
                                    } while ((u32)(precisionChar - 0x30) <= 9);
                                }
                            } else {
                                precision = field<s32>(argPos, 0x0);
                                argPos = (u8*)argPos + 0x4;
                                formatPos = &formatPos[1];
                                if (precision < 0) precision = -1;
                            }
                        }
                        s32 lengthChar = (s8)*formatPos;
                        if (lengthChar == 0x68) {
                            char nextLengthChar = formatPos[1];
                            formatPos = &formatPos[1];
                            if (nextLengthChar == 0x68) {
                                flags |= 0x100;
                                formatPos = &formatPos[1];
                            } else {
                                flags |= 64;
                            }
                        } else if (lengthChar == 0x6C) {
                            char nextLengthChar2 = formatPos[1];
                            formatPos = &formatPos[1];
                            if (nextLengthChar2 == 0x6C) {
                                flags |= 128;
                                formatPos = &formatPos[1];
                            } else {
                                flags |= 32;
                            }
                        }
                        s32 convChar = (s8)*formatPos;
                        if (convChar == 0x6E) {
                            const char* writtenNum = &outPos[(s32)buffer * -1];
                            if ((flags & 0x100) == 0) {
                                if ((flags & 64) != 0) {
                                    s32 outShortPtr = field<s32>(argPos, 0x0);
                                    argPos = (u8*)argPos + 0x4;
                                    field<u16>(outShortPtr, 0x0) = (s32)writtenNum;
                                } else if ((flags & 128) == 0) {
                                    s32 outIntPtr = field<s32>(argPos, 0x0);
                                    argPos = (u8*)argPos + 0x4;
                                    field<s32>(outIntPtr, 0x0) = (s32)writtenNum;
                                } else {
                                    s32 outLongPtr = field<s32>(argPos, 0x0);
                                    argPos = (u8*)argPos + 0x4;
                                    field<s32>(outLongPtr, 0x0) = (s32)writtenNum;
                                    field<s32>(outLongPtr, 0x4) = (s32)writtenNum >> 0x1F;
                                }
                            }
                        } else {
                            if (convChar > 0x6E) {
                                if (convChar != 0x73) {
                                    if (convChar > 0x73) {
                                        if (convChar == 0x75) {
                                            flags |= 0x1000;
                                            goto L9F;
                                        }
                                        if (convChar != 0x78) goto L2D6;
                                        goto L9C;
                                    }
                                    if (convChar == 0x6F) {
                                        flags |= 0x1000;
                                        base = 8;
                                        goto L9F;
                                    }
                                    if (convChar != 0x70) goto L2D6;
                                    flags |= 4;
                                    precision = 8;
                                    goto L9C;
                                }
                                s32 argString = field<s32>(argPos, 0x0);
                                argPos = (u8*)argPos + 0x4;
                                s32 stringLength = 0;
                                if (precision >= 0) {
                                    while (stringLength < precision && field<u8>(argString, stringLength) != 0) {
                                        stringLength++;
                                    }
                                } else if (field<u8>(argString, 0x0) != 0) {
                                    do {
                                        stringLength++;
                                    } while (field<u8>(argString, stringLength) != 0);
                                }
                                s32 stringPadNum = width - stringLength;
                                if ((flags & 8) == 0) {
                                    s32 stringPadChar = (flags & 16) == 0 ? 32 : 0x30;
                                    if (stringPadNum > 0) {
                                        s32 v14 = restSize;
                                        if ((u32)v14 > (u32)stringPadNum) v14 = stringPadNum;
                                        if (v14 != 0) {
                                            const char* p15 = &outPos[-1];
                                            if ((v14 & 1) != 0) {
                                                ((char*)p15)[1] = stringPadChar;
                                                p15 = &p15[1];
                                            }
                                            s32 v15 = (u32)v14 >> 1;
                                            if (v15 != 0) {
                                                do {
                                                    ((char*)p15)[1] = stringPadChar;
                                                    v15--;
                                                    ((char*)p15)[2] = stringPadChar;
                                                    p15 = &p15[2];
                                                } while (v15 != 0);
                                            }
                                        }
                                        restSize -= v14;
                                        outPos = &outPos[stringPadNum];
                                    }
                                    if (stringLength <= 0) goto L1E0;
                                    s32 v16 = restSize;
                                    if ((u32)v16 > (u32)stringLength) v16 = stringLength;
                                    if (v16 != 0) {
                                        s32 v17 = argString - 1;
                                        const char* p16 = &outPos[-1];
                                        if ((v16 & 1) != 0) {
                                            u8 v18 = field<u8>(v17, 0x1);
                                            v17++;
                                            ((char*)p16)[1] = v18;
                                            p16 = &p16[1];
                                        }
                                        s8 v19 = field<s8>(v17, 0x1);
                                        s32 v20 = (u32)v16 >> 1;
                                        if (v20 != 0) {
                                            do {
                                                u8 v21 = field<u8>(v17, 0x2);
                                                v17 += 2;
                                                ((char*)p16)[1] = v19;
                                                v19 = field<s8>(v17, 0x1);
                                                v20--;
                                                ((char*)p16)[2] = v21;
                                                p16 = &p16[2];
                                            } while (v20 != 0);
                                        }
                                    }
                                    restSize -= v16;
                                    newOutPos = &outPos[stringLength];
                                } else {
                                    if (stringLength > 0) {
                                        s32 v22 = restSize;
                                        if ((u32)v22 > (u32)stringLength) v22 = stringLength;
                                        if (v22 != 0) {
                                            s32 v23 = argString - 1;
                                            const char* p18 = &outPos[-1];
                                            if ((v22 & 1) != 0) {
                                                u8 v24 = field<u8>(v23, 0x1);
                                                v23++;
                                                ((char*)p18)[1] = v24;
                                                p18 = &p18[1];
                                            }
                                            s8 v25 = field<s8>(v23, 0x1);
                                            s32 v26 = (u32)v22 >> 1;
                                            if (v26 != 0) {
                                                do {
                                                    u8 v27 = field<u8>(v23, 0x2);
                                                    v23 += 2;
                                                    ((char*)p18)[1] = v25;
                                                    v25 = field<s8>(v23, 0x1);
                                                    v26--;
                                                    ((char*)p18)[2] = v27;
                                                    p18 = &p18[2];
                                                } while (v26 != 0);
                                            }
                                        }
                                        restSize -= v22;
                                        outPos = &outPos[stringLength];
                                    }
                                    if (stringPadNum <= 0) goto L1E0;
                                    s32 v28 = restSize;
                                    if ((u32)v28 > (u32)stringPadNum) v28 = stringPadNum;
                                    if (v28 != 0) {
                                        const char* p19 = &outPos[-1];
                                        if ((v28 & 1) != 0) {
                                            ((char*)p19)[1] = 32;
                                            p19 = &p19[1];
                                        }
                                        s32 v29 = (u32)v28 >> 1;
                                        if (v29 != 0) {
                                            do {
                                                ((char*)p19)[1] = 32;
                                                v29--;
                                                ((char*)p19)[2] = 32;
                                                p19 = &p19[2];
                                            } while (v29 != 0);
                                        }
                                    }
                                    restSize -= v28;
                                    newOutPos = &outPos[stringPadNum];
                                }
                            } else {
                                if (convChar != 0x63) {
                                    if (convChar > 0x63) {
                                        if (convChar != 0x64 && convChar != 0x69) goto L2D6;
                                        goto L9F;
                                    }
                                    if (convChar != 0x25) {
                                        if (convChar != 0x58) goto L2D6;
                                        hexLetterOffset = 0x37;
                                        goto L9C;
                                    }
                                    if (&specStart[1] != formatPos) goto L2D6;
                                    formatPos = &formatPos[1];
                                    if (restSize != 0) {
                                        *((char*)outPos) = convChar;
                                        restSize--;
                                    }
                                    newOutPos2 = &outPos[1];
                                    goto L2F3;
                                }
                                if (precision >= 0) goto L2D6;
                                s32 argChar = field<s32>(argPos, 0x0);
                                argPos = (u8*)argPos + 0x4;
                                s32 charPadNum = width - 1;
                                if ((flags & 8) == 0) {
                                    s32 charPadChar = (flags & 16) == 0 ? 32 : 0x30;
                                    if (charPadNum > 0) {
                                        s32 v33 = restSize;
                                        if ((u32)v33 > (u32)charPadNum) v33 = charPadNum;
                                        if (v33 != 0) {
                                            const char* p20 = &outPos[-1];
                                            if ((v33 & 1) != 0) {
                                                ((char*)p20)[1] = charPadChar;
                                                p20 = &p20[1];
                                            }
                                            s32 v34 = (u32)v33 >> 1;
                                            if (v34 != 0) {
                                                do {
                                                    ((char*)p20)[1] = charPadChar;
                                                    v34--;
                                                    ((char*)p20)[2] = charPadChar;
                                                    p20 = &p20[2];
                                                } while (v34 != 0);
                                            }
                                        }
                                        restSize -= v33;
                                        outPos = &outPos[charPadNum];
                                    }
                                    if (restSize != 0) {
                                        *((char*)outPos) = argChar;
                                        restSize--;
                                    }
                                    newOutPos = &outPos[1];
                                } else {
                                    if (restSize != 0) {
                                        *((char*)outPos) = argChar;
                                        restSize--;
                                    }
                                    const char* p21 = &outPos[1];
                                    outPos = p21;
                                    if (charPadNum <= 0) goto L1E0;
                                    s32 v35 = restSize;
                                    if ((u32)v35 > (u32)charPadNum) v35 = charPadNum;
                                    if (v35 != 0) {
                                        const char* p22 = &p21[-1];
                                        if ((v35 & 1) != 0) {
                                            ((char*)p22)[1] = 32;
                                            p22 = &p22[1];
                                        }
                                        s32 v36 = (u32)v35 >> 1;
                                        if (v36 != 0) {
                                            do {
                                                ((char*)p22)[1] = 32;
                                                v36--;
                                                ((char*)p22)[2] = 32;
                                                p22 = &p22[2];
                                            } while (v36 != 0);
                                        }
                                    }
                                    restSize -= v35;
                                    newOutPos = &outPos[charPadNum];
                                }
                            }
                            outPos = newOutPos;
                            goto L1E0;
                        L2D6:;
                            specLength = &formatPos[(s32)specStart * -1];
                            if ((s32)specLength <= 0) goto L2F4;
                            specCopyNum = (const char*)restSize;
                            if (specCopyNum > specLength) specCopyNum = specLength;
                            if (specCopyNum) {
                                const char* p26 = &specStart[-1];
                                const char* p27 = &outPos[-1];
                                if (((s32)specCopyNum & 1) != 0) {
                                    char p262 = p26[1];
                                    p26 = &p26[1];
                                    ((char*)p27)[1] = p262;
                                    p27 = &p27[1];
                                }
                                s32 p263 = (s8)p26[1];
                                s32 v37 = (s32)specCopyNum >> 1;
                                if (v37 != 0) {
                                    do {
                                        char p264 = p26[2];
                                        p26 = &p26[2];
                                        ((char*)p27)[1] = p263;
                                        p263 = (s8)p26[1];
                                        v37--;
                                        ((char*)p27)[2] = p264;
                                        p27 = &p27[2];
                                    } while (v37 != 0);
                                }
                            }
                            restSize -= (s32)specCopyNum;
                            newOutPos2 = &specLength[(s32)outPos];
                        L2F3:;
                            outPos = newOutPos2;
                            goto L2F4;
                        L9C:;
                            flags |= 0x1000;
                            base = 16;
                        L9F:;
                            if ((flags & 8) != 0) flags &= ~16;
                            s32 valueHigh = 0;
                            if (precision >= 0) {
                                flags &= ~16;
                            } else {
                                precision = 1;
                            }
                            s32 prefixNum = valueHigh;
                            s32 isCharLength = flags & 0x100;
                            if ((flags & 0x1000) == 0) {
                                if (isCharLength == 0) {
                                    if ((flags & 64) != 0) {
                                        s32 argShort = field<s32>(argPos, 0x0);
                                        argPos = (u8*)argPos + 0x4;
                                        valueLow = (s16)argShort;
                                    } else {
                                        if ((flags & 128) != 0) {
                                            s32 argLongPtr = (s32)((u8*)argPos + 0x7) & ~7;
                                            argPos = (void*)(argLongPtr + 8);
                                            valueLow = field<s32>(argLongPtr, 0x0);
                                            valueHigh = field<s32>(argLongPtr, 0x4);
                                            goto LE3;
                                        }
                                        valueLow = field<s32>(argPos, 0x0);
                                        argPos = (u8*)argPos + 0x4;
                                    }
                                    valueHigh = valueLow >> 0x1F;
                                } else {
                                    s32 argCharValue = field<s32>(argPos, 0x0);
                                    argPos = (u8*)argPos + 0x4;
                                    valueLow = (s8)argCharValue;
                                    valueHigh = valueLow >> 0x1F;
                                }
                            LE3:;
                                if ((valueHigh & (s32)0x80000000) == 0) {
                                    if (valueHigh != 0 || valueLow != 0 || precision != 0) {
                                        if ((flags & 2) != 0) {
                                            prefixNum = 1;
                                            field<u8>(prefix, 0x0) = 0x2B;
                                        } else if ((flags & 1) != 0) {
                                            prefixNum = 1;
                                            field<u8>(prefix, 0x0) = 32;
                                        }
                                    }
                                } else {
                                    s32 invertedLow = ~valueLow;
                                    valueLow = ~valueLow + 1;
                                    valueHigh = ~valueHigh + ((u32)(invertedLow + 1) < (u32)1);
                                    prefixNum = 1;
                                    field<u8>(prefix, 0x0) = 0x2D;
                                }
                            } else {
                                if (isCharLength != 0) {
                                    s32 argUChar = field<s32>(argPos, 0x0);
                                    argPos = (u8*)argPos + 0x4;
                                    valueLow = (u8)argUChar;
                                    flags &= ~3;
                                    if ((flags & 4) == 0) goto LFD;
                                } else if ((flags & 64) != 0) {
                                    s32 argUShort = field<s32>(argPos, 0x0);
                                    argPos = (u8*)argPos + 0x4;
                                    valueLow = (u16)argUShort;
                                    flags &= ~3;
                                    if ((flags & 4) == 0) goto LFD;
                                } else if ((flags & 128) == 0) {
                                    valueLow = field<s32>(argPos, 0x0);
                                    argPos = (u8*)argPos + 0x4;
                                    flags &= ~3;
                                    if ((flags & 4) == 0) goto LFD;
                                } else {
                                    s32 argULongPtr = (s32)((u8*)argPos + 0x7) & ~7;
                                    argPos = (void*)(argULongPtr + 8);
                                    valueLow = field<s32>(argULongPtr, 0x0);
                                    valueHigh = field<s32>(argULongPtr, 0x4);
                                    flags &= ~3;
                                    if ((flags & 4) == 0) goto LFD;
                                }
                                s32 prefixBase = base;
                                if (prefixBase != 16) {
                                    if (prefixBase == 8) {
                                        prefixNum = 1;
                                        field<u8>(prefix, 0x0) = 0x30;
                                    }
                                } else if (valueHigh != 0 || valueLow != 0) {
                                    prefixNum = 2;
                                    field<u8>(prefix, 0x0) = hexLetterOffset + 0x21;
                                    field<u8>(prefix, 0x1) = 0x30;
                                }
                            }
                        LFD:;
                            s32 digitBase = base;
                            s32 digitNum = 0;
                            if (digitBase == 8) {
                                while (valueHigh != 0 || valueLow != 0) {
                                    s32 octalDigit = (valueLow & 7) + 0x30;
                                    valueLow = (u32)valueLow >> 3 | valueHigh << 0x1D;
                                    field<u8>(digits, digitNum) = octalDigit;
                                    valueHigh = (u32)valueHigh >> 3;
                                    digitNum++;
                                }
                            } else if (digitBase == 0xA) {
                                if (valueHigh != 0) {
                                    while (valueHigh != 0 || valueLow != 0) {
                                        s32 quotientLow = (s32)((s64)((u64)join(valueLow, valueHigh) / (u64)join(0xA, 0)));
                                        valueHigh = (s32)(((s64)((u64)join(valueLow, valueHigh) / (u64)join(0xA, 0))) >> 32);
                                        s32 decimalDigit = valueLow - (s32)((s64)((u64)(u32)0xA * (u32)quotientLow));
                                        valueLow = quotientLow;
                                        field<u8>(digits, digitNum) = decimalDigit + 0x30;
                                        digitNum++;
                                    }
                                } else {
                                    s32 v53 = valueLow;
                                    if (v53 != 0) {
                                        s32 v54 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)valueLow)) >> 32) >> 3;
                                        s32 v56 = v54;
                                        s32 v55 = ((u32)v53 >= 0);
                                        s32 v57 = v56;
                                        field<u8>(digits, digitNum) = valueLow + -v54 * 0xA + 0x30;
                                        digitNum++;
                                        while (v57 != 0) {
                                            s32 v58 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)v56)) >> 32) >> 3;
                                            s32 v59 = (v55 != 0);
                                            field<u8>(digits, digitNum) = v56 + -v58 * 0xA + 0x30;
                                            digitNum++;
                                            if (v58 == 0) break;
                                            s32 v60 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)v58)) >> 32) >> 3;
                                            v56 = v60;
                                            v55 = (v59 != 0);
                                            v57 = v56;
                                            field<u8>(digits, digitNum) = v58 + -v60 * 0xA + 0x30;
                                            digitNum++;
                                        }
                                    }
                                }
                            } else if (digitBase == 16) {
                                while (valueHigh != 0 || valueLow != 0) {
                                    s32 hexDigit = valueLow & 0xF;
                                    s32 v62 = hexDigit;
                                    valueLow = (u32)valueLow >> 4 | valueHigh << 0x1C;
                                    if (v62 >= 0xA) hexDigit += hexLetterOffset;
                                    if (v62 < 0xA) hexDigit += 0x30;
                                    field<u8>(digits, digitNum) = hexDigit;
                                    valueHigh = (u32)valueHigh >> 4;
                                    digitNum++;
                                }
                            }
                            if (prefixNum > 0 && field<u8>(prefix, 0x0) == 0x30) {
                                field<u8>(digits, digitNum) = 0x30;
                                prefixNum = 0;
                                digitNum++;
                            }
                            s32 zeroPadNum = precision - digitNum;
                            if ((flags & 16) != 0) {
                                s32 widthZeroPadNum = width - digitNum - prefixNum;
                                if (widthZeroPadNum > zeroPadNum) zeroPadNum = widthZeroPadNum;
                            }
                            if (zeroPadNum > 0) width -= zeroPadNum;
                            s32 spacePadNum = width - (prefixNum + digitNum);
                            if ((flags & 8) == 0 && spacePadNum > 0) {
                                s32 v66 = restSize;
                                if ((u32)v66 > (u32)spacePadNum) v66 = spacePadNum;
                                if (v66 != 0) {
                                    const char* p28 = &outPos[-1];
                                    if ((v66 & 1) != 0) {
                                        ((char*)p28)[1] = 32;
                                        p28 = &p28[1];
                                    }
                                    s32 v67 = (u32)v66 >> 1;
                                    if (v67 != 0) {
                                        do {
                                            ((char*)p28)[1] = 32;
                                            v67--;
                                            ((char*)p28)[2] = 32;
                                            p28 = &p28[2];
                                        } while (v67 != 0);
                                    }
                                }
                                restSize -= v66;
                                outPos = &outPos[spacePadNum];
                            }
                            s32 prefixEnd = prefixNum + 1;
                            s32 m = 1;
                            if (prefixEnd > 1) {
                                do {
                                    prefixNum--;
                                    s8 prefixChar = field<s8>(prefix, prefixNum);
                                    if (restSize != 0) {
                                        *((char*)outPos) = prefixChar;
                                        restSize--;
                                    }
                                    m++;
                                    outPos = &outPos[1];
                                } while (m < prefixEnd);
                            }
                            if (zeroPadNum > 0) {
                                s32 v70 = restSize;
                                if ((u32)v70 > (u32)zeroPadNum) v70 = zeroPadNum;
                                if (v70 != 0) {
                                    const char* p29 = &outPos[-1];
                                    if ((v70 & 1) != 0) {
                                        ((char*)p29)[1] = 0x30;
                                        p29 = &p29[1];
                                    }
                                    s32 v71 = (u32)v70 >> 1;
                                    if (v71 != 0) {
                                        do {
                                            ((char*)p29)[1] = 0x30;
                                            v71--;
                                            ((char*)p29)[2] = 0x30;
                                            p29 = &p29[2];
                                        } while (v71 != 0);
                                    }
                                }
                                restSize -= v70;
                                outPos = &outPos[zeroPadNum];
                            }
                            s32 digitEnd = digitNum + 1;
                            s32 n = 1;
                            if (digitEnd > 1) {
                                do {
                                    digitNum--;
                                    s8 digitChar = field<s8>(digits, digitNum);
                                    if (restSize != 0) {
                                        *((char*)outPos) = digitChar;
                                        restSize--;
                                    }
                                    n++;
                                    outPos = &outPos[1];
                                } while (n < digitEnd);
                            }
                            if ((flags & 8) != 0 && spacePadNum > 0) {
                                s32 v74 = restSize;
                                if ((u32)v74 > (u32)spacePadNum) v74 = spacePadNum;
                                if (v74 != 0) {
                                    const char* p30 = &outPos[-1];
                                    if ((v74 & 1) != 0) {
                                        ((char*)p30)[1] = 32;
                                        p30 = &p30[1];
                                    }
                                    s32 v75 = (u32)v74 >> 1;
                                    if (v75 != 0) {
                                        do {
                                            ((char*)p30)[1] = 32;
                                            v75--;
                                            ((char*)p30)[2] = 32;
                                            p30 = &p30[2];
                                        } while (v75 != 0);
                                    }
                                }
                                restSize -= v74;
                                outPos = &outPos[spacePadNum];
                            }
                        }
                    L1E0:;
                        formatPos = &formatPos[1];
                        goto L2F4;
                    }
                    flags |= 1;
                }
                if (*formatPos != 0x2A) goto L3E;
                s32 argWidth = field<s32>(argPos, 0x0);
                argPos = (u8*)argPos + 0x4;
                formatPos = &formatPos[1];
                width = argWidth;
                if (argWidth >= 0) goto L4D;
                flags |= 8;
                width = -argWidth;
                goto L4D;
            }
            formatPos = &formatPos[1];
            if (restSize != 0) {
                *((char*)outPos) = formatChar;
                restSize--;
            }
            outPos = &outPos[1];
        L2F4:;
        } while (*formatPos != 0);
    }
    if (restSize != 0) {
        *((char*)outPos) = 0;
    } else if (size != 0) {
        ((char*)buffer)[size - 1] = 0;
    }
    return (s32)&outPos[(s32)buffer * -1];
}
