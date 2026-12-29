#include "Library/Camera/AnimCameraParts.hpp"

#include "Library/Camera/AnimCamera.hpp"
#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Fog/ViewUpdater.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimFrameController.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/CalculatedTransformIdentity.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResLightingLookupTable.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/SceneNode.hpp"
#include "Library/Nw/WorldMatrixUpdater.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::AnimCamera::v3()
{
    typedef f32 (*PlayPolicy)(f32 startFrame, f32 endFrame, f32 frame, void* userData);

    nw::gfx::AnimEvaluator* evaluator = (nw::gfx::AnimEvaluator*)mGfxCamera->mAnimBinding->mAnimObjectsBegin[0];
    nw::gfx::AnimFrameController& controller = evaluator->mAnimFrameController;
    f32 frame = ((PlayPolicy)controller.mPlayPolicy)(controller.mStartFrame, controller.mEndFrame, 0.0f, controller.mUserData);
    controller.mLastFrame = controller.mFrame;
    controller.mFrame = frame;
    evaluator->mIsCacheDirty = true;

    mGfxCamera->updateWorldMatrix(mWorldMatrixUpdater);
    mGfxCamera->mLocalTransform.mFlags |= 0x800;
    mGfxCamera->mAnimBinding->evaluate(0);
    mGfxCamera->mAnimBinding->evaluate(1);
    mGfxCamera->updateMatrices();
}

void al::AnimCamera::calc()
{
    f32 fovyRadian;
    f32 x;
    f32 y;
    f32 z;
    nw::gfx::Camera* gfxCamera = mGfxCamera;
    f32 m = gfxCamera->mLocalTransform.mMtx.m[1][3];
    f32 m2 = gfxCamera->mLocalTransform.mMtx.m[2][3];
    mPosition.x = mGfxCamera->mLocalTransform.mMtx.m[0][3];
    mPosition.y = m;
    mPosition.z = m2;
    sead::Vector3f* targetPosition = gfxCamera->getTargetPosition();
    x = targetPosition->x;
    sead::Vector3f* targetPosition7 = mGfxCamera->getTargetPosition();
    y = targetPosition7->y;
    sead::Vector3f* targetPosition13 = mGfxCamera->getTargetPosition();
    mLookAt.z = targetPosition13->z;
    mLookAt.x = x;
    mLookAt.y = y;
    sead::Vector3f* upwardVector = mGfxCamera->getUpwardVector();
    f32 x2 = upwardVector->x;
    sead::Vector3f* upwardVector7 = mGfxCamera->getUpwardVector();
    f32 y2 = upwardVector7->y;
    sead::Vector3f* upwardVector13 = mGfxCamera->getUpwardVector();
    z = upwardVector13->z;
    mUp.x = x2;
    mUp.y = y2;
    mUp.z = z;
    transformVector(&mPosition, mBaseMtx, &mPosition);
    transformVector(&mLookAt, mBaseMtx, &mLookAt);
    rotateVector(&mUp, mBaseMtx, &mUp);
    fovyRadian = 0.0f;
    mGfxCamera->getPerspective(&fovyRadian, NULL, NULL, NULL);
    mVisionParam->mFovyDegree = fovyRadian * 57.295776f;
    nw::gfx::AnimBinding* animBinding = mGfxCamera->mAnimBinding;
    if (animBinding) {
        for (s32 i = 0; i < (s32)((u8*)animBinding->mAnimObjectsEnd + -(s32)animBinding->mAnimObjectsBegin) >> 2; i++) {
            void* animObjectsBegin = animBinding->mAnimObjectsBegin[i];
            if (animObjectsBegin) vcall<void>(animObjectsBegin, 0x14);
        }
    }
    mGfxCamera->updateWorldMatrix(mWorldMatrixUpdater);
    nw::gfx::Camera* gfxCamera2 = mGfxCamera;
    gfxCamera2->mLocalTransform.mFlags |= 0x800;
    mGfxCamera->mAnimBinding->evaluate(0);
    mGfxCamera->mAnimBinding->evaluate(1);
    mGfxCamera->updateMatrices();
}

void al::AnimCamera::load(al::ByamlIter* iter)
{

}

al::AnimCamera::AnimCamera(const char* a1)
    : al::Camera(a1)
{
    mResource = NULL;
    mGfxCamera = NULL;
    mWorldMatrixUpdater = NULL;
    mBaseMtx = NULL;
}

sead::Vector3f* nw::gfx::Camera::getUpwardVector()
{
    nw::gfx::ViewUpdater* viewUpdater = mViewUpdater;
    s32 v = vcall<s32>(viewUpdater, 0x14);
    if (v == 0 || (field<s32>(v, 0x0) & 0x40000000) == 0) v = 0;
    return (sead::Vector3f*)(v + 0x14);
}

sead::Vector3f* nw::gfx::Camera::getTargetPosition()
{
    nw::gfx::ViewUpdater* viewUpdater = mViewUpdater;
    s32 v = vcall<s32>(viewUpdater, 0x14);
    s32 v3 = v != 0 && (field<s32>(v, 0x0) & (s32)0x80000000) != 0 ? v : 0;
    nw::gfx::ViewUpdater* viewUpdater2 = mViewUpdater;
    s32 v4 = vcall<s32>(viewUpdater2, 0x14);
    if (v4 == 0 || (field<s32>(v4, 0x0) & 0x40000000) == 0) v4 = 0;
    if (v3 == 0) return v4 == 0 ? (sead::Vector3f*)8 : (sead::Vector3f*)(v4 + 8);
    return (sead::Vector3f*)(v3 + 8);
}

void nw::gfx::Camera::updateMatrices()
{
    s32 b58[3];
    s32 v10;
    nw::gfx::SceneNode* parent = mParent;
    f32 m = mWorldMatrix.m[1][3];
    f32 m2 = mWorldMatrix.m[2][3];
    field<f32>(b58, 0x0) = mWorldMatrix.m[0][3];
    field<f32>(b58, 0x4) = m;
    field<f32>(b58, 0x8) = m2;
    nw::gfx::ViewUpdater* viewUpdater = mViewUpdater;
    if (!parent) {
        sead::Matrix34f* matrix34f = nn::math::MTX34Identity();
        vcall<void>(viewUpdater, 0xC, (s32)&mViewMatrix, (s32)matrix34f, (s32)b58);
    } else {
        sead::Matrix34f* worldMtx = parent->getWorldMtx();
        vcall<void>(viewUpdater, 0xC, (s32)&mViewMatrix, (s32)worldMtx, (s32)b58);
    }
    if (!nn::math::MTX34Inverse(&mInverseViewMatrix, &mViewMatrix)) {
        sead::Matrix34f* matrix34f2 = nn::math::MTX34Identity();
        copy<5>(&mInverseViewMatrix, matrix34f2);
        copy<5>(&mInverseViewMatrix.m[1][1], &matrix34f2->m[1][1]);
        copy<2>(&mInverseViewMatrix.m[2][2], &matrix34f2->m[2][2]);
    }
    nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
    vcall<void>(projectionUpdater, 0xC, (s32)&mProjectionMatrix, (s32)&mTextureProjectionMatrix);
    f32 m3 = mProjectionMatrix.m[5];
    f32 m4 = mProjectionMatrix.m[10];
    f32 m5 = mProjectionMatrix.m[11];
    f32 m6 = mProjectionMatrix.m[4];
    f32 m7 = mProjectionMatrix.m[6];
    f32 m8 = mProjectionMatrix.m[15];
    f32 m9 = mProjectionMatrix.m[7];
    f32 m10 = mProjectionMatrix.m[8];
    f32 m11 = mProjectionMatrix.m[9];
    f32 m12 = mProjectionMatrix.m[13];
    f32 m13 = mProjectionMatrix.m[14];
    f32 m14 = mProjectionMatrix.m[0];
    f32 m15 = mProjectionMatrix.m[12];
    f32 m16 = mProjectionMatrix.m[1];
    f32 m17 = mProjectionMatrix.m[2];
    f32 m18 = mProjectionMatrix.m[3];
    sead::Matrix44f* matrix44f = &mInverseProjectionMatrix;
    f32 x21 = (m3 * m4 * m8 + m7 * m5 * m12 + m9 * m11 * m13) * m14 + m16 * (m6 * m5 * m13 + m7 * m10 * m8 + m9 * m4 * m15) + m17 * (m6 * m11 * m8 + m3 * m5 * m15 + m9 * m10 * m12) + m18 * (m6 * m4 * m12 + m3 * m10 * m13 + m7 * m11 * m15) - m14 * (m3 * m5 * m13 + m7 * m11 * m8 + m9 * m4 * m12) - m16 * (m6 * m4 * m8 + m7 * m5 * m15 + m9 * m10 * m13) - m17 * (m6 * m5 * m12 + m3 * m10 * m8 + m9 * m11 * m15) - m18 * (m6 * m11 * m13 + m3 * m4 * m15 + m7 * m10 * m12);
    if (x21 == 0.0f) {
        v10 = 0;
    } else {
        f32 x22 = 1.0f / x21;
        f32 x23 = m7 * m11 - m3 * m4;
        f32 x24 = m9 * m12 - m3 * m8;
        f32 x25 = m11 * m8 - m5 * m12;
        f32 x26 = m10 * m8 - m5 * m15;
        f32 x27 = m9 * m4 - m7 * m5;
        f32 x28 = m4 * m8 - m5 * m13;
        f32 x29 = m9 * m10 - m6 * m5;
        f32 x30 = m7 * m8 - m9 * m13;
        f32 x31 = m4 * m12 - m11 * m13;
        f32 x32 = m4 * m15 - m10 * m13;
        f32 x33 = m6 * m8 - m9 * m15;
        f32 x34 = m6 * m4 - m7 * m10;
        f32 x35 = m7 * m15 - m6 * m13;
        f32 x36 = m3 * m5 - m9 * m11;
        f32 x37 = m11 * m15 - m10 * m12;
        f32 x38 = m3 * m13 - m7 * m12;
        f32 x39 = m3 * m10 - m6 * m11;
        f32 x40 = m6 * m12 - m3 * m15;
        v10 = 1;
        matrix44f->m[0] = (m3 * x28 - m7 * x25 - m9 * x31) * x22;
        matrix44f->m[1] = (m17 * x25 + m18 * x31 - m16 * x28) * x22;
        matrix44f->m[2] = (m16 * x30 + m17 * x24 + m18 * x38) * x22;
        matrix44f->m[3] = (m16 * x27 + m17 * x36 + m18 * x23) * x22;
        matrix44f->m[4] = (m7 * x26 + m9 * x32 - m6 * x28) * x22;
        matrix44f->m[5] = (m14 * x28 - m17 * x26 - m18 * x32) * x22;
        matrix44f->m[6] = (m17 * x33 + m18 * x35 - m14 * x30) * x22;
        matrix44f->m[7] = (m17 * x29 + m18 * x34 - m14 * x27) * x22;
        matrix44f->m[8] = (m6 * x25 - m3 * x26 - m9 * x37) * x22;
        matrix44f->m[9] = (m16 * x26 + m18 * x37 - m14 * x25) * x22;
        matrix44f->m[10] = (m18 * x40 - m14 * x24 - m16 * x33) * x22;
        matrix44f->m[11] = (m18 * x39 - m14 * x36 - m16 * x29) * x22;
        matrix44f->m[12] = (m6 * x31 - m3 * x32 + m7 * x37) * x22;
        matrix44f->m[13] = (m16 * x32 - m17 * x37 - m14 * x31) * x22;
        matrix44f->m[14] = (-m17 * x40 - m14 * x38 - m16 * x35) * x22;
        matrix44f->m[15] = (-m17 * x39 - m14 * x23 - m16 * x34) * x22;
    }
    if (v10 == 0) {
        sead::Matrix44f* matrix44f2 = nn::math::MTX44Identity();
        copy<6>(&mInverseProjectionMatrix, matrix44f2);
        matrix44f = (sead::Matrix44f*)&matrix44f2->m[12];
        copy<6>(&mInverseProjectionMatrix.m[6], &matrix44f2->m[6]);
        copy<4>(&mInverseProjectionMatrix.m[12], matrix44f);
    }
}

void nw::gfx::Camera::updateWorldMatrix(nw::gfx::WorldMatrixUpdater* updater)
{
    sead::Vector3f vector;
    f32 y;
    nw::gfx::CalculatedTransform* calculatedTransform;
    bool v4;
    f32 z;
    if ((s32)(0x800 & ~mLocalTransform.mFlags) == 0) {
        if ((sIdentityTransformGuard & 1) != 0) {
            calculatedTransform = &sIdentityTransform;
            if ((sIdentityTransformGuard & 1) != 0) goto L63;
        } else {
            bool v = __cxa_guard_acquire(&sIdentityTransformGuard);
            if (!v) {
                calculatedTransform = &sIdentityTransform;
                if ((sIdentityTransformGuard & 1) != 0) goto L63;
            } else {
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
                nn::math::MTX34Copy(&sIdentityTransform.mMtx, &sIdentityMtx34);
                sIdentityTransform.mScale.x = 1.0f;
                sIdentityTransform.mScale.y = 1.0f;
                sIdentityTransform.mScale.z = 1.0f;
                sIdentityTransform.mFlags = 0x7E1;
                calculatedTransform = &sIdentityTransform;
                if ((sIdentityTransformGuard & 1) != 0) goto L63;
            }
        }
        v4 = __cxa_guard_acquire(&sIdentityTransformGuard);
        if (v4) {
            nw::gfx::CalculatedTransform* calculatedTransform2 = calculatedTransform;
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
            nn::math::MTX34Copy(&calculatedTransform2->mMtx, &sIdentityMtx34);
            calculatedTransform2->mScale.x = 1.0f;
            calculatedTransform2->mScale.y = 1.0f;
            calculatedTransform2->mScale.z = 1.0f;
            calculatedTransform2->mFlags = 0x7E1;
        }
    L63:;
        nw::gfx::calcWorldTransformBasic(updater, &mWorldTransform, &vector, &mLocalTransform, calculatedTransform, &sIdentityTransform);
        f32 x13 = vector.x;
        y = vector.y;
        z = vector.z;
        f32 x14 = 1.0000001e-6f;
        if (x13 * x13 + y * y + z * z < 1.0000001e-6f) {
            x13 = x13 < 0.0f ? -1.0000001e-6f : x14;
            y = y < 0.0f ? -1.0000001e-6f : x14;
            if (z < 0.0f) x14 = -1.0000001e-6f;
            vector.z = x14;
        }
        f32 z2 = vector.z;
        mWorldTransform.mScale.x = x13;
        mWorldTransform.mScale.y = y;
        mWorldTransform.mScale.z = z2;
        nn::math::MTX34MultScale(&mWorldMatrix, &mWorldTransform.mMtx, &mLocalTransform.mScale);
        s32 v9 = mWorldTransform.mFlags & ~0x7E0;
        mWorldTransform.mFlags = v9;
        if ((8 & ~v9) != 0) {
            mWorldTransform.mFlags = v9 & ~0x600;
            f32 x19 = mWorldTransform.mScale.x;
            if (x19 == mWorldTransform.mScale.y && x19 == mWorldTransform.mScale.z) {
                s32 v10 = v9 & ~0x600 | 0x400;
                mWorldTransform.mFlags = v10;
                if (bits(mWorldTransform.mScale.x) == 0x3F800000) mWorldTransform.mFlags = v10 | 0x200;
            }
        }
        mLocalTransform.mFlags &= ~0x800;
    }
}

void nw::gfx::Camera::getPerspective(f32* fovy, f32* aspect, f32* near, f32* far)
{
    nw::gfx::ProjectionUpdater* projectionUpdater = mProjectionUpdater;
    s32 v = vcall<s32>(projectionUpdater, 0x14);
    if (v == 0 || (field<s32>(v, 0x0) & 0x20000000) == 0) v = 0;
    if (fovy) *fovy = field<f32>(v, 0x10);
    if (aspect) *aspect = field<f32>(v, 0xC);
    if (near) *near = field<f32>(v, 0x4);
    if (far) *far = field<f32>(v, 0x8);
}
