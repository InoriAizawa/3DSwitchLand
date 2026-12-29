#include "Library/Nw/ResTransformAnim.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/BaseAnimEvaluator.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/MathTransform.hpp"
#include "Library/Nw/PlayPolicyLoop.hpp"
#include "Library/Nw/PlayPolicyOnetime.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Library/Nw/ResMatrixCurve.hpp"
#include "Library/Nw/ResQuatCurve.hpp"
#include "Library/Nw/ResQuatCurveKey.hpp"
#include "Library/Nw/ResVectorCurve.hpp"
#include "Library/Nw/ResVectorCurveKey.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

// Works out scale, rotation and translation from their curves; what has neither a curve nor a constant keeps its original value, if that is asked for.
nw::gfx::CalculatedTransform* nw::gfx::TransformAnimEvaluator::evaluateTransformAnim(nw::gfx::CalculatedTransform* out, nw::anim::ResTransformAnim* anim, nw::math::Transform3* original, f32 frame, bool isUseOriginal)
{
    s32 transform[9];
    f32 usedRotateY;
    f32 usedRotateZ;
    f32 usedTranslateX;
    f32 usedTranslateY;
    f32 usedTranslateZ;
    f32 scaleX;
    f32 usedScaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 newRotateX;
    f32 rotateX;
    f32 newRotateY;
    f32 rotateY;
    f32 newRotateZ;
    f32 translateX;
    f32 translateY;
    f32 translateZ;
    f32 usedScaleY;
    f32 usedScaleZ;
    f32 usedRotateX;
    u32 flags = anim->mFlags;
    bool isIgnoreScale = mIsIgnoreScale;
    if (!isUseOriginal) {
        if (!isIgnoreScale) {
            if ((s32)(flags & 0x10000) == 0) {
                if ((s32)(flags & 64) != 0) {
                    scaleX = anim->mScaleX;
                } else {
                    s32 scaleXOffset = bits(anim->mScaleX);
                    scaleX = (scaleXOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + scaleXOffset + 0xC))->evaluate(frame);
                }
                out->mScale.x = scaleX;
            }
            if ((s32)(flags & 0x20000) == 0) {
                if ((s32)(anim->mFlags & 128) != 0) {
                    scaleY = anim->mScaleY;
                } else {
                    s32 scaleYOffset = bits(anim->mScaleY);
                    scaleY = (scaleYOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + scaleYOffset + 0x10))->evaluate(frame);
                }
                out->mScale.y = scaleY;
            }
            if ((s32)(flags & 0x40000) == 0) {
                if ((s32)(anim->mFlags & 0x100) != 0) {
                    scaleZ = anim->mScaleZ;
                } else {
                    s32 scaleZOffset = bits(anim->mScaleZ);
                    scaleZ = (scaleZOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + scaleZOffset + 0x14))->evaluate(frame);
                }
                out->mScale.z = scaleZ;
            }
        }
        bool isIgnoreRotate = mIsIgnoreRotate;
        if (!isIgnoreRotate && (s32)(0x380000 & ~flags) != 0) {
            if ((s32)(flags & 0x80000) != 0) {
                newRotateX = original->mRotate.x;
            } else {
                if ((s32)(anim->mFlags & 0x200) != 0) {
                    rotateX = anim->mRotateX;
                } else {
                    s32 rotateXOffset = bits(anim->mRotateX);
                    rotateX = (rotateXOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + rotateXOffset + 0x18))->evaluate(frame);
                }
                newRotateX = rotateX;
            }
            if ((s32)(flags & 0x100000) != 0) {
                newRotateY = original->mRotate.y;
            } else {
                if ((s32)(anim->mFlags & 0x400) != 0) {
                    rotateY = anim->mRotateY;
                } else {
                    s32 rotateYOffset = bits(anim->mRotateY);
                    rotateY = (rotateYOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + rotateYOffset + 0x1C))->evaluate(frame);
                }
                newRotateY = rotateY;
            }
            if ((s32)(flags & 0x200000) != 0) {
                newRotateZ = original->mRotate.z;
            } else if ((s32)(anim->mFlags & 0x800) != 0) {
                newRotateZ = anim->mRotateZ;
            } else {
                s32 rotateZOffset = bits(anim->mRotateZ);
                newRotateZ = (rotateZOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + rotateZOffset + 0x20))->evaluate(frame);
            }
            f32 oldTranslateX = out->mMtx.m[0][3];
            f32 oldTranslateY = out->mMtx.m[1][3];
            f32 oldTranslateZ = out->mMtx.m[2][3];
            nw::math::MTX34RotXYZRad(&out->mMtx, newRotateX, newRotateY, newRotateZ);
            out->mMtx.m[0][3] = oldTranslateX;
            out->mMtx.m[1][3] = oldTranslateY;
            out->mMtx.m[2][3] = oldTranslateZ;
            out->mFlags |= 0x800;
        }
        if (!mIsIgnoreTranslate) {
            if ((s32)(flags & 0x800000) == 0) {
                if ((s32)(anim->mFlags & 0x2000) != 0) {
                    translateX = anim->mTranslateX;
                } else {
                    s32 translateXOffset = bits(anim->mTranslateX);
                    translateX = (translateXOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + translateXOffset + 0x28))->evaluate(frame);
                }
                out->mMtx.m[0][3] = translateX;
            }
            if ((s32)(flags & 0x1000000) == 0) {
                if ((s32)(anim->mFlags & 0x4000) != 0) {
                    translateY = anim->mTranslateY;
                } else {
                    s32 translateYOffset = bits(anim->mTranslateY);
                    translateY = (translateYOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + translateYOffset + 0x2C))->evaluate(frame);
                }
                out->mMtx.m[1][3] = translateY;
            }
            if ((s32)(flags & 0x2000000) == 0) {
                if ((s32)(anim->mFlags & 0x8000) != 0) {
                    translateZ = anim->mTranslateZ;
                } else {
                    s32 translateZOffset = bits(anim->mTranslateZ);
                    translateZ = (translateZOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + translateZOffset + 0x30))->evaluate(frame);
                }
                out->mMtx.m[2][3] = translateZ;
            }
        }
    } else {
        if (isIgnoreScale) {
            copy<3>(transform, original);
        } else {
            if ((s32)(flags & 0x10000) != 0) {
                usedScaleX = original->mScale.x;
            } else if ((s32)(anim->mFlags & 64) != 0) {
                usedScaleX = anim->mScaleX;
            } else {
                s32 scaleX3 = bits(anim->mScaleX);
                usedScaleX = (scaleX3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + scaleX3 + 0xC))->evaluate(frame);
            }
            field<f32>(transform, 0x0) = usedScaleX;
            if ((s32)(flags & 0x20000) != 0) {
                usedScaleY = original->mScale.y;
            } else if ((s32)(anim->mFlags & 128) != 0) {
                usedScaleY = anim->mScaleY;
            } else {
                s32 scaleY3 = bits(anim->mScaleY);
                usedScaleY = (scaleY3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + scaleY3 + 0x10))->evaluate(frame);
            }
            field<f32>(transform, 0x4) = usedScaleY;
            if ((s32)(flags & 0x40000) != 0) {
                usedScaleZ = original->mScale.z;
            } else if ((s32)(anim->mFlags & 0x100) != 0) {
                usedScaleZ = anim->mScaleZ;
            } else {
                s32 scaleZ3 = bits(anim->mScaleZ);
                usedScaleZ = (scaleZ3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + scaleZ3 + 0x14))->evaluate(frame);
            }
            field<f32>(transform, 0x8) = usedScaleZ;
        }
        if (!mIsIgnoreRotate) {
            if ((s32)(flags & 0x80000) != 0) {
                usedRotateX = original->mRotate.x;
            } else if ((s32)(anim->mFlags & 0x200) != 0) {
                usedRotateX = anim->mRotateX;
            } else {
                s32 rotateX3 = bits(anim->mRotateX);
                usedRotateX = (rotateX3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + rotateX3 + 0x18))->evaluate(frame);
            }
            field<f32>(transform, 0xC) = usedRotateX;
            if ((s32)(flags & 0x100000) != 0) {
                usedRotateY = original->mRotate.y;
            } else if ((s32)(anim->mFlags & 0x400) != 0) {
                usedRotateY = anim->mRotateY;
            } else {
                s32 rotateY3 = bits(anim->mRotateY);
                usedRotateY = (rotateY3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + rotateY3 + 0x1C))->evaluate(frame);
            }
            field<f32>(transform, 0x10) = usedRotateY;
            if ((s32)(flags & 0x200000) != 0) {
                usedRotateZ = original->mRotate.z;
            } else if ((s32)(anim->mFlags & 0x800) != 0) {
                usedRotateZ = anim->mRotateZ;
            } else {
                s32 rotateZ2 = bits(anim->mRotateZ);
                usedRotateZ = (rotateZ2 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + rotateZ2 + 0x20))->evaluate(frame);
            }
            field<f32>(transform, 0x14) = usedRotateZ;
        } else {
            copy<3>((void*)((s32)transform + 0xC), &original->mRotate);
        }
        if (!mIsIgnoreTranslate) {
            if ((s32)(flags & 0x800000) != 0) {
                usedTranslateX = original->mTranslate.x;
            } else if ((s32)(anim->mFlags & 0x2000) != 0) {
                usedTranslateX = anim->mTranslateX;
            } else {
                s32 translateX3 = bits(anim->mTranslateX);
                usedTranslateX = (translateX3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + translateX3 + 0x28))->evaluate(frame);
            }
            field<f32>(transform, 0x18) = usedTranslateX;
            if ((s32)(flags & 0x1000000) != 0) {
                usedTranslateY = original->mTranslate.y;
            } else if ((s32)(anim->mFlags & 0x4000) != 0) {
                usedTranslateY = anim->mTranslateY;
            } else {
                s32 translateY3 = bits(anim->mTranslateY);
                usedTranslateY = (translateY3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + translateY3 + 0x2C))->evaluate(frame);
            }
            field<f32>(transform, 0x1C) = usedTranslateY;
            if ((s32)(flags & 0x2000000) != 0) {
                usedTranslateZ = original->mTranslate.z;
            } else if ((s32)(anim->mFlags & 0x8000) != 0) {
                usedTranslateZ = anim->mTranslateZ;
            } else {
                s32 translateZ3 = bits(anim->mTranslateZ);
                usedTranslateZ = (translateZ3 == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + translateZ3 + 0x30))->evaluate(frame);
            }
            field<f32>(transform, 0x20) = usedTranslateZ;
        } else {
            copy<3>((void*)((s32)transform + 0x18), &original->mTranslate);
        }
        copy<3>(&out->mScale, transform);
        nw::math::MTX34RotXYZRad(&out->mMtx, field<f32>(transform, 0xC), field<f32>(transform, 0x10), field<f32>(transform, 0x14));
        f32 newTranslateY = field<f32>(transform, 0x1C);
        f32 newTranslateZ = field<f32>(transform, 0x20);
        out->mMtx.m[0][3] = field<f32>(transform, 0x18);
        out->mMtx.m[1][3] = newTranslateY;
        out->mMtx.m[2][3] = newTranslateZ;
    }
    out->mFlags |= 0x800;
    updateIgnoreFlags(out);
    s32 hasRotateCurve = 0x380000 & ~flags;
    if (hasRotateCurve != 0) out->mFlags &= ~128;
    s32 hasTranslateCurve = 0x3800000 & ~flags;
    if (hasTranslateCurve != 0) out->mFlags &= ~0x100;
    if ((s32)(0x70000 & ~flags) != 0) out->mFlags &= ~0x200;
    out->updateIdentityFlags();
    return out;
}

void nw::gfx::CalculatedTransform::updateIdentityFlags()
{
    s32 v = mFlags & ~0x60;
    s32 v2 = 0x180 & ~v;
    mFlags = v;
    if (v2 == 0) {
        mFlags = v | 64;
        if ((0x200 & ~(v | 64)) == 0) mFlags = v | 0x60;
    }
}

void nw::gfx::CalculatedTransform::updateTranslateZeroFlag()
{
    u32 flags = mFlags;
    if ((s32)(4 & ~flags) != 0) mFlags = mMtx.m[0][3] == 0.0f && mMtx.m[1][3] == 0.0f && mMtx.m[2][3] == 0.0f ? (s32)(flags | 0x100) : (s32)(flags & ~0x100);
}

void nw::gfx::CalculatedTransform::updateRotateIdentityFlagByDiagonal()
{
    u32 flags = mFlags;
    if ((s32)(16 & ~flags) != 0) mFlags = bits(mMtx.m[0][0]) == 0x3F800000 && bits(mMtx.m[1][1]) == 0x3F800000 ? (s32)(flags | 128) : (s32)(flags & ~128);
}

// A part that is ignored counts as missing.
void nw::gfx::TransformAnimEvaluator::updateIgnoreFlags(nw::gfx::CalculatedTransform* transform)
{
    s32 clearedFlags = transform->mFlags & ~0x40000000;
    transform->mFlags = clearedFlags;
    transform->mFlags = !mIsIgnoreScale ? clearedFlags & ~8 : clearedFlags | 8;
    u32 flags = transform->mFlags;
    s32 newFlags = !mIsIgnoreRotate ? (s32)(flags & ~16) : (s32)(flags | 16);
    transform->mFlags = newFlags;
    transform->mFlags = !mIsIgnoreTranslate ? newFlags & ~4 : newFlags | 4;
}

// The curve holds a finished matrix for each frame.
nw::gfx::CalculatedTransform* nw::gfx::evaluateMatrixCurve(nw::gfx::CalculatedTransform* out, nw::anim::ResMatrixCurve* curve, f32 frame)
{
    f32 wrappedFrame = ((nw::anim::ResFloatCurve*)curve)->wrapFrame(frame);
    s32 matrixIndex = toUInt(wrappedFrame);
    if (curve->mEndFrame == wrappedFrame) matrixIndex++;
    nn::math::MTX34Copy(&out->mMtx, &curve->mMatrices[matrixIndex]);
    return out;
}

void nn::math::MTX34Copy(sead::Matrix34f* out, sead::Matrix34f* in)
{
    if (in == out) return;
    f32 m = in->m[0][1];
    f32 m2 = in->m[0][2];
    f32 m3 = in->m[0][3];
    f32 m4 = in->m[1][0];
    f32 m5 = in->m[1][1];
    f32 m8 = in->m[1][2];
    f32 m9 = in->m[1][3];
    f32 m10 = in->m[2][0];
    f32 m11 = in->m[2][1];
    f32 m6 = in->m[2][2];
    f32 m7 = in->m[2][3];
    out->m[0][0] = in->m[0][0];
    out->m[0][1] = m;
    out->m[0][2] = m2;
    out->m[0][3] = m3;
    out->m[1][0] = m4;
    out->m[1][1] = m5;
    out->m[1][2] = m8;
    out->m[1][3] = m9;
    out->m[2][0] = m10;
    out->m[2][1] = m11;
    out->m[2][2] = m6;
    out->m[2][3] = m7;
}

void nw::gfx::TransformAnimEvaluator::changeAnim(nw::anim::ResAnim* resAnim)
{
    s32 playPolicy;
    if (!mIsCacheSizeFixed && mCache.mBegin != mCache.mEnd) mCache.resize(resAnim->mMemberNum);
    mResAnim = resAnim;
    mAnimFrameController.mStepFrame = 1.0f;
    mAnimFrameController.mStartFrame = 0.0f;
    mAnimFrameController.mEndFrame = resAnim->mFrameNum;
    mAnimFrameController.mLastFrame = 0.0f;
    mAnimFrameController.mFrame = 0.0f;
    u8 loopMode = resAnim->mLoopMode;
    if (loopMode == 0) {
        playPolicy = (s32)&nw::gfx::playPolicyOnetime;
    } else {
        if (loopMode != 1) goto L1E;
        playPolicy = (s32)&nw::gfx::playPolicyLoop;
    }
    mAnimFrameController.mPlayPolicy = (void*)playPolicy;
L1E:;
    mIsCacheDirty = true;
    nw::gfx::AnimGroup* animGroup = mAnimGroup;
    release();
    tryBind(animGroup);
}

void nw::gfx::TransformAnimEvaluator::updateCache()
{
    if (mCache.mBegin != mCache.mEnd && mIsCacheDirty) {
        if (mResAnim) {
            for (s32 i = 0; mAnimGroup->mResAnimGroup->mMemberNum > i; i++) {
                s32 animIndex = mAnimIndicesBegin[i];
                if (animIndex != sNotFoundIndex) getResult(&mCache.mBegin[animIndex], i);
            }
        }
        mIsCacheDirty = false;
    }
}

// Gives the original value back to the parts of a joint that the animation has no curve for.
void nw::gfx::TransformAnimEvaluator::resetMissingCurves(nw::gfx::AnimGroup* animGroup, nw::anim::ResAnim* resAnim)
{
    s32 memberAnim;
    s32 rotateTranslateMask;
    s32 scaleMask;
    for (s32 i = 0; animGroup->mResAnimGroup->mMemberNum > i; i++) {
        s32 animIndex = mAnimIndicesBegin[i];
        if (animIndex != sNotFoundIndex) {
            s32 membersOffset = resAnim->mMembersOffset;
            s32 members = (s32)(membersOffset == 0 ? NULL : (u8*)resAnim + membersOffset + 0x1C);
            if (members != 0) {
                s32 member = members + (animIndex << 4);
                s32 memberOffset = field<s32>(member, 0x28);
                if (memberOffset != 0) {
                    memberAnim = memberOffset + member + 0x28;
                    goto L1B;
                }
            }
            memberAnim = 0;
        L1B:;
            s32 primitiveType = field<s32>(memberAnim, 0x8);
            if (primitiveType == 5 || primitiveType == 8) {
                s32 animFlags = field<s32>(memberAnim, 0x0);
                void* target = animGroup->mTargetsBegin[i];
                void* originalValue = animGroup->mOriginalValues[i];
                if (primitiveType != 5) {
                    rotateTranslateMask = 0x18;
                    scaleMask = 32;
                } else {
                    rotateTranslateMask = 0x3B80000;
                    scaleMask = 0x70000;
                }
                s32 isTargetChanged = 0;
                if ((rotateTranslateMask & animFlags) != 0) {
                    nw::math::MTX34RotXYZRad((sead::Matrix34f*)target, field<f32>(originalValue, 0xC), field<f32>(originalValue, 0x10), field<f32>(originalValue, 0x14));
                    f32 translateY = field<f32>(originalValue, 0x1C);
                    f32 translateZ = field<f32>(originalValue, 0x20);
                    field<f32>(target, 0xC) = field<f32>(originalValue, 0x18);
                    field<f32>(target, 0x1C) = translateY;
                    field<f32>(target, 0x2C) = translateZ;
                    isTargetChanged = 1;
                    field<s32>(target, 0x3C) |= 0x800;
                }
                if ((animFlags & scaleMask) == 0) {
                    if (isTargetChanged == 0) goto L6E;
                } else {
                    copy<3>((u8*)target + 0x30, originalValue);
                    field<s32>(target, 0x3C) |= 0x800;
                }
                updateIgnoreFlags((nw::gfx::CalculatedTransform*)target);
                s32 targetFlags = field<s32>(target, 0x3C);
                if ((8 & ~targetFlags) != 0) {
                    field<s32>(target, 0x3C) = targetFlags & ~0x600;
                    f32 scaleX = field<f32>(target, 0x30);
                    if (scaleX == field<f32>(target, 0x34) && scaleX == field<f32>(target, 0x38)) {
                        s32 uniformScaleFlags = targetFlags & ~0x600 | 0x400;
                        field<s32>(target, 0x3C) = uniformScaleFlags;
                        if (bits(scaleX) == 0x3F800000) field<s32>(target, 0x3C) = uniformScaleFlags | 0x200;
                    }
                }
                ((nw::gfx::CalculatedTransform*)target)->updateRotateIdentityFlagByDiagonal();
                ((nw::gfx::CalculatedTransform*)target)->updateTranslateZeroFlag();
                ((nw::gfx::CalculatedTransform*)target)->updateIdentityFlags();
                nw::gfx::CalculatedTransform* begin = mCache.mBegin;
                if (begin != mCache.mEnd) {
                    nw::gfx::CalculatedTransform* calculatedTransform = &begin[animIndex];
                    copy<9>(calculatedTransform, target);
                    copy<7>(&calculatedTransform->mMtx.m[2][1], (u8*)target + 0x24);
                }
            }
        }
    L6E:;
    }
}

s32 nw::gfx::TransformAnimEvaluator::tryBind(nw::gfx::AnimGroup* animGroup)
{
    s32 result = nw::gfx::BaseAnimEvaluator::tryBind(animGroup);
    s32 bindResult = result;
    if ((result & (s32)0x80000000) >= 0) {
        resetMissingCurves(animGroup, mResAnim);
        result = bindResult;
        mAnimGroup = animGroup;
    }
    return result;
}

nw::gfx::TransformAnimEvaluator::~TransformAnimEvaluator()
{
    nw::gfx::CalculatedTransform* begin = mCache.mBegin;
    nw::gfx::CalculatedTransform* end = mCache.mEnd;
    s32 i = 1;
    s32 v = i;
    if (i + ((s32)((u8*)end + -(s32)begin) >> 6) > 1) {
        do {
            i++;
        } while (v + ((s32)((u8*)end + -(s32)begin) >> 6) > i);
    }
    mCache.mEnd = begin;
    nw::os::IAllocator* allocator = mCache.mAllocator;
    if (allocator && begin) vcall<void>(allocator, 0xC, (s32)begin);
}

// The curve holds one value for each frame; frames outside of it repeat as the curve says.
void nw::gfx::evaluateScaleCurve(sead::Vector3f* out, u32* flags, nw::anim::ResVectorCurve* curve, f32 frame)
{
    s32 newFlags;
    f32 currentFrame;
    if ((s32)(curve->mFlags & 1) != 0) {
        currentFrame = curve->mStartFrame;
    } else {
        currentFrame = ((nw::anim::ResFloatCurve*)curve)->wrapFrame(frame);
    }
    s32 keyIndex = toUInt(currentFrame);
    nw::anim::ResVectorCurveKey* key = &curve->mKeys[keyIndex];
    f32 ratio = currentFrame - (f32)(u32)keyIndex;
    if (ratio != 0.0f) {
        if (curve->mEndFrame != currentFrame) {
            f32 nextFrame = ((nw::anim::ResFloatCurve*)curve)->wrapFrame(currentFrame + 1.0f);
            f32 valueX = key->mValue.x;
            nw::anim::ResVectorCurveKey* nextKey = &curve->mKeys[toUInt(nextFrame)];
            out->x = valueX + ratio * (nextKey->mValue.x - valueX);
            f32 valueY = key->mValue.y;
            out->y = valueY + ratio * (nextKey->mValue.y - valueY);
            f32 valueZ = key->mValue.z;
            out->z = valueZ + ratio * (nextKey->mValue.z - valueZ);
            *flags = nextKey->mFlags & key->mFlags | *flags;
            return;
        }
        s32 lastKey = (s32)((u8*)curve + keyIndex * 16 + 0x20);
        out->x = field<f32>(lastKey, 0x0);
        out->y = field<f32>(lastKey, 0x4);
        out->z = field<f32>(lastKey, 0x8);
        newFlags = field<s32>(lastKey, 0xC) | *flags;
    } else {
        out->x = key->mValue.x;
        out->y = key->mValue.y;
        out->z = key->mValue.z;
        newFlags = *flags | key->mFlags;
    }
    *flags = newFlags;
}

void nw::gfx::evaluateTranslateCurve(nw::gfx::CalculatedTransform* out, u32* flags, nw::anim::ResVectorCurve* curve, f32 frame)
{
    s32 newFlags;
    f32 currentFrame;
    if ((s32)(curve->mFlags & 1) != 0) {
        currentFrame = curve->mStartFrame;
    } else {
        currentFrame = ((nw::anim::ResFloatCurve*)curve)->wrapFrame(frame);
    }
    s32 keyIndex = toUInt(currentFrame);
    nw::anim::ResVectorCurveKey* key = &curve->mKeys[keyIndex];
    f32 ratio = currentFrame - (f32)(u32)keyIndex;
    if (ratio != 0.0f) {
        if (curve->mEndFrame != currentFrame) {
            f32 nextFrame = ((nw::anim::ResFloatCurve*)curve)->wrapFrame(currentFrame + 1.0f);
            f32 valueY = key->mValue.y;
            f32 valueX = key->mValue.x;
            nw::anim::ResVectorCurveKey* nextKey = &curve->mKeys[toUInt(nextFrame)];
            f32 nextValueZ = nextKey->mValue.z;
            f32 translateY = valueY + ratio * (nextKey->mValue.y - valueY);
            f32 valueZ = key->mValue.z;
            out->mMtx.m[0][3] = valueX + ratio * (nextKey->mValue.x - valueX);
            out->mMtx.m[1][3] = translateY;
            out->mMtx.m[2][3] = valueZ + ratio * (nextValueZ - valueZ);
            *flags = nextKey->mFlags & key->mFlags | *flags;
            return;
        }
        s32 lastKey = (s32)((u8*)curve + keyIndex * 16 + 0x20);
        out->mMtx.m[0][3] = field<f32>(lastKey, 0x0);
        out->mMtx.m[1][3] = field<f32>(lastKey, 0x4);
        out->mMtx.m[2][3] = field<f32>(lastKey, 0x8);
        newFlags = field<s32>(lastKey, 0xC) | *flags;
    } else {
        out->mMtx.m[0][3] = key->mValue.x;
        out->mMtx.m[1][3] = key->mValue.y;
        out->mMtx.m[2][3] = key->mValue.z;
        newFlags = *flags | key->mFlags;
    }
    *flags = newFlags;
}

void nw::gfx::CalculatedTransform::setIdentityFlags(u32 flags)
{
    s32 missingFlags = 0x180 & ~flags;
    u32 oldFlags = mFlags;
    s32 newFlags = flags & ~0x60;
    if (missingFlags == 0) newFlags |= 64;
    if ((s32)(0x240 & ~flags) == 0) newFlags |= 32;
    mFlags = oldFlags & ~0x7E0 | newFlags;
}

// The curve holds a quaternion for each frame, which is made into a matrix.
void nw::gfx::evaluateRotateCurve(nw::gfx::CalculatedTransform* out, u32* flags, nw::anim::ResQuatCurve* curve, f32 frame)
{
    s32 newFlags;
    f32 w;
    f32 m12;
    f32 y;
    f32 m02;
    f32 m01;
    f32 m10;
    f32 m20;
    f32 m21;
    f32 m00;
    f32 m11;
    f32 m22;
    f32 z;
    f32 currentFrame = ((nw::anim::ResFloatCurve*)curve)->wrapFrame(frame);
    if ((s32)(curve->mFlags & 1) != 0) currentFrame = curve->mStartFrame;
    s32 keyIndex = toUInt(currentFrame);
    nw::anim::ResQuatCurveKey* key = &curve->mKeys[keyIndex];
    f32 ratio = currentFrame - (f32)(u32)keyIndex;
    if (ratio != 0.0f) {
        if (curve->mEndFrame != currentFrame) {
            f32 nextFrame = ((nw::anim::ResFloatCurve*)curve)->wrapFrame(currentFrame + 1.0f);
            w = key->mValue.w;
            y = key->mValue.y;
            z = key->mValue.z;
            s32 nextKeyIndex = toUInt(nextFrame);
            f32 x9 = key->mValue.x;
            nw::anim::ResQuatCurveKey* nextKey = &curve->mKeys[nextKeyIndex];
            f32 quatX = x9 + ratio * (nextKey->mValue.x - x9);
            f32 quatW = w + ratio * (nextKey->mValue.w - w);
            f32 quatY = y + ratio * (nextKey->mValue.y - y);
            newFlags = nextKey->mFlags & key->mFlags | *flags;
            f32 quatZ = z + ratio * (nextKey->mValue.z - z);
            f32 scale = 2.0f / (quatX * quatX + quatY * quatY + quatZ * quatZ + quatW * quatW);
            f32 x15 = quatW * (quatX * scale);
            f32 x16 = quatY * (quatY * scale);
            f32 x17 = quatW * (quatZ * scale);
            f32 x18 = quatX * (quatZ * scale);
            f32 x19 = quatY * (quatZ * scale);
            f32 x20 = quatZ * (quatZ * scale);
            f32 x21 = quatX * (quatX * scale);
            f32 x22 = quatX * (quatY * scale);
            f32 x23 = quatW * (quatY * scale);
            m12 = x19 - x15;
            m02 = x18 + x23;
            m01 = x22 - x17;
            m10 = x22 + x17;
            m20 = x18 - x23;
            m21 = x19 + x15;
            m00 = 1.0f - (x16 + x20);
            m11 = 1.0f - (x21 + x20);
            m22 = 1.0f - (x21 + x16);
        } else {
            s32 lastKey = (s32)((u8*)curve + keyIndex * 20 + 0x24);
            f32 x33 = field<f32>(lastKey, 0x0);
            f32 x34 = field<f32>(lastKey, 0x4);
            f32 x35 = field<f32>(lastKey, 0x8);
            f32 x36 = field<f32>(lastKey, 0xC);
            newFlags = field<s32>(lastKey, 0x10) | *flags;
            f32 x37 = 2.0f / (x33 * x33 + x34 * x34 + x35 * x35 + x36 * x36);
            f32 x38 = x36 * (x33 * x37);
            f32 x39 = x34 * (x34 * x37);
            f32 x40 = x36 * (x35 * x37);
            f32 x41 = x33 * (x35 * x37);
            f32 x42 = x34 * (x35 * x37);
            f32 x43 = x35 * (x35 * x37);
            f32 x44 = x33 * (x33 * x37);
            f32 x45 = x33 * (x34 * x37);
            f32 x46 = x36 * (x34 * x37);
            m12 = x42 - x38;
            m02 = x41 + x46;
            m01 = x45 - x40;
            m10 = x45 + x40;
            m20 = x41 - x46;
            m21 = x42 + x38;
            m00 = 1.0f - (x39 + x43);
            m11 = 1.0f - (x44 + x43);
            m22 = 1.0f - (x44 + x39);
        }
        *flags = newFlags;
    } else {
        f32 x47 = key->mValue.x;
        f32 y2 = key->mValue.y;
        f32 z2 = key->mValue.z;
        f32 w2 = key->mValue.w;
        *flags |= key->mFlags;
        f32 x48 = 2.0f / (x47 * x47 + y2 * y2 + z2 * z2 + w2 * w2);
        f32 x49 = w2 * (x47 * x48);
        f32 x50 = y2 * (y2 * x48);
        f32 x51 = w2 * (z2 * x48);
        f32 x52 = x47 * (z2 * x48);
        f32 x53 = y2 * (z2 * x48);
        f32 x54 = z2 * (z2 * x48);
        f32 x55 = x47 * (x47 * x48);
        f32 x56 = x47 * (y2 * x48);
        f32 x57 = w2 * (y2 * x48);
        m12 = x53 - x49;
        m02 = x52 + x57;
        m01 = x56 - x51;
        m10 = x56 + x51;
        m20 = x52 - x57;
        m21 = x53 + x49;
        m00 = 1.0f - (x50 + x54);
        m11 = 1.0f - (x55 + x54);
        m22 = 1.0f - (x55 + x50);
    }
    out->mMtx.m[0][0] = m00;
    out->mMtx.m[0][1] = m01;
    out->mMtx.m[0][2] = m02;
    out->mMtx.m[1][0] = m10;
    out->mMtx.m[1][1] = m11;
    out->mMtx.m[1][2] = m12;
    out->mMtx.m[2][0] = m20;
    out->mMtx.m[2][1] = m21;
    out->mMtx.m[2][2] = m22;
}

bool nw::gfx::TransformAnimEvaluator::hasMemberAnim(s32 memberIndex)
{
    if (mResAnim) {
        if (mAnimIndicesBegin[memberIndex] != sNotFoundIndex) return true;
    } else if (memberIndex >= 0 && mAnimGroup->mResAnimGroup->mMemberNum > memberIndex) {
        return true;
    }
    return false;
}

void nw::gfx::TransformAnimEvaluator::evaluateToTarget(nw::gfx::CalculatedTransform* target, s32 memberIndex)
{
    evaluateMember(target, memberIndex, false);
}

// Returns NULL if the animation has nothing for this joint.
nw::gfx::CalculatedTransform* nw::gfx::TransformAnimEvaluator::evaluateMember(nw::gfx::CalculatedTransform* out, s32 memberIndex, bool isUseOriginal)
{
    nw::anim::ResTransformAnim* memberAnim;
    nw::gfx::CalculatedTransform* result = (nw::gfx::CalculatedTransform*)hasMemberAnim(memberIndex);
    if (result) {
        nw::gfx::CalculatedTransform* begin = mCache.mBegin;
        if (begin == mCache.mEnd || mIsCacheDirty || !mResAnim) {
            nw::anim::ResAnim* resAnim = mResAnim;
            void* originalValue = mAnimGroup->mOriginalValues[memberIndex];
            if (!resAnim) {
                copy<3>(&out->mScale, originalValue);
                nw::math::MTX34RotXYZRad(&out->mMtx, field<f32>(originalValue, 0xC), field<f32>(originalValue, 0x10), field<f32>(originalValue, 0x14));
                f32 translateY = field<f32>(originalValue, 0x1C);
                f32 translateZ = field<f32>(originalValue, 0x20);
                out->mMtx.m[0][3] = field<f32>(originalValue, 0x18);
                out->mMtx.m[1][3] = translateY;
                out->mMtx.m[2][3] = translateZ;
                out->mFlags |= 0x800;
                updateIgnoreFlags(out);
                u32 flags = out->mFlags;
                if ((s32)(8 & ~flags) != 0) {
                    out->mFlags = flags & ~0x600;
                    f32 scaleX = out->mScale.x;
                    if (scaleX == out->mScale.y && scaleX == out->mScale.z) {
                        s32 uniformScaleFlags = flags & ~0x600 | 0x400;
                        out->mFlags = uniformScaleFlags;
                        if (bits(out->mScale.x) == 0x3F800000) out->mFlags = uniformScaleFlags | 0x200;
                    }
                }
                out->updateRotateIdentityFlagByDiagonal();
                out->updateTranslateZeroFlag();
                out->updateIdentityFlags();
            } else {
                s32 membersOffset = resAnim->mMembersOffset;
                s32 animIndex = mAnimIndicesBegin[memberIndex];
                nw::anim::ResMatrixCurve* matrixCurve = NULL;
                nw::anim::ResMatrixCurve* members = membersOffset == 0 ? matrixCurve : (nw::anim::ResMatrixCurve*)((u8*)resAnim + membersOffset + 0x1C);
                if (!members) {
                    memberAnim = NULL;
                } else {
                    s32 member = (s32)((u8*)members + animIndex * 16);
                    s32 memberOffset = field<s32>(member, 0x28);
                    memberAnim = memberOffset == 0 ? (nw::anim::ResTransformAnim*)matrixCurve : (nw::anim::ResTransformAnim*)(memberOffset + member + 0x28);
                }
                s32 primitiveType = memberAnim->mPrimitiveType;
                if (primitiveType == 5) {
                    evaluateTransformAnim(out, memberAnim, (nw::math::Transform3*)originalValue, mAnimFrameController.mFrame, isUseOriginal);
                } else if (primitiveType == 8) {
                    evaluateBakedTransformAnim(out, (nw::anim::ResBakedTransformAnim*)memberAnim, (nw::math::Transform3*)originalValue, mAnimFrameController.mFrame, isUseOriginal);
                } else if (primitiveType == 9) {
                    s32 curveOffset = bits(memberAnim->mScaleX);
                    f32* curveOffsetPtr = &memberAnim->mScaleX;
                    f32 frame = mAnimFrameController.mFrame;
                    if (curveOffset != 0) matrixCurve = (nw::anim::ResMatrixCurve*)((u8*)curveOffsetPtr + curveOffset);
                    nw::gfx::evaluateMatrixCurve(out, matrixCurve, frame);
                }
            }
        } else {
            nw::gfx::CalculatedTransform* cachedTransform = &begin[mAnimIndicesBegin[memberIndex]];
            copy<9>(out, cachedTransform);
            copy<7>(&out->mMtx.m[2][1], &cachedTransform->mMtx.m[2][1]);
        }
        result = out;
    }
    return result;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::TransformAnimEvaluator::getRuntimeTypeInfo()
{
    return &sTransformAnimEvaluatorTypeInfo;
}

nw::gfx::CalculatedTransform* nw::gfx::TransformAnimEvaluator::evaluateBakedTransformAnim(nw::gfx::CalculatedTransform* out, nw::anim::ResBakedTransformAnim* anim, nw::math::Transform3* original, f32 frame, bool isUseOriginal)
{
    u32 newFlags;
    f32 originalTranslateY;
    f32 originalTranslateZ;
    u32 flags = anim->mFlags;
    newFlags = 0;
    if (!isUseOriginal) newFlags = out->mFlags;
    if ((s32)(flags & 16) == 0) {
        f32 rotateFrame = frame;
        newFlags &= ~128;
        s32 rotateOffset = anim->mRotateOffset;
        if ((s32)(anim->mFlags & 2) != 0) rotateFrame = 0.0f;
        nw::gfx::evaluateRotateCurve(out, &newFlags, rotateOffset != 0 ? (nw::anim::ResQuatCurve*)((u8*)anim + rotateOffset + 0xC) : NULL, rotateFrame);
        out->mFlags |= 0x800;
    }
    if ((s32)(flags & 8) == 0) {
        f32 translateFrame = frame;
        newFlags &= ~0x100;
        s32 translateOffset = anim->mTranslateOffset;
        if ((s32)(anim->mFlags & 1) != 0) translateFrame = 0.0f;
        nw::gfx::evaluateTranslateCurve(out, &newFlags, translateOffset != 0 ? (nw::anim::ResVectorCurve*)((u8*)anim + translateOffset + 0x10) : NULL, translateFrame);
        out->mFlags |= 0x800;
    }
    if ((s32)(flags & 32) == 0) {
        newFlags &= ~0x600;
        s32 scaleOffset = anim->mScaleOffset;
        if ((s32)(anim->mFlags & 4) == 0) {
            nw::gfx::evaluateScaleCurve(&out->mScale, &newFlags, scaleOffset != 0 ? (nw::anim::ResVectorCurve*)((u8*)anim + scaleOffset + 0x14) : NULL, frame);
        } else {
            nw::gfx::evaluateScaleCurve(&out->mScale, &newFlags, scaleOffset != 0 ? (nw::anim::ResVectorCurve*)((u8*)anim + scaleOffset + 0x14) : NULL, 0.0f);
        }
        out->mFlags |= 0x800;
    }
    if (isUseOriginal) {
        if ((s32)(flags & 16) == 0) {
            if ((s32)(flags & 8) == 0) {
                if ((s32)(flags & 32) == 0) goto LA4;
                goto L8E;
            }
        } else {
            f32 translateX = out->mMtx.m[0][3];
            f32 translateY = out->mMtx.m[1][3];
            f32 translateZ = out->mMtx.m[2][3];
            nw::math::MTX34RotXYZRad(&out->mMtx, original->mRotate.x, original->mRotate.y, original->mRotate.z);
            out->mMtx.m[0][3] = translateX;
            out->mMtx.m[1][3] = translateY;
            out->mMtx.m[2][3] = translateZ;
            out->mFlags |= 0x800;
            if (original->mRotate.x == 0.0f) {
                if (original->mRotate.y == 0.0f) {
                    if (original->mRotate.z != 0.0f) {
                        if ((s32)(flags & 8) == 0) {
                            if ((s32)(flags & 32) == 0) goto LA4;
                            goto L8E;
                        }
                    } else {
                        newFlags |= 128;
                        if ((s32)(flags & 8) == 0) {
                            if ((s32)(flags & 32) == 0) goto LA4;
                            goto L8E;
                        }
                    }
                } else if ((s32)(flags & 8) == 0) {
                    if ((s32)(flags & 32) == 0) goto LA4;
                    goto L8E;
                }
            } else if ((s32)(flags & 8) == 0) {
                if ((s32)(flags & 32) == 0) goto LA4;
                goto L8E;
            }
        }
        originalTranslateY = original->mTranslate.y;
        originalTranslateZ = original->mTranslate.z;
        out->mMtx.m[0][3] = original->mTranslate.x;
        out->mMtx.m[1][3] = originalTranslateY;
        out->mMtx.m[2][3] = originalTranslateZ;
        out->mFlags |= 0x800;
        if (original->mTranslate.x == 0.0f) {
            if (original->mTranslate.y == 0.0f) {
                if (original->mTranslate.z != 0.0f) {
                    if ((s32)(flags & 32) == 0) goto LA4;
                } else {
                    newFlags |= 0x100;
                    if ((s32)(flags & 32) == 0) goto LA4;
                }
            } else if ((s32)(flags & 32) == 0) {
                goto LA4;
            }
        } else if ((s32)(flags & 32) == 0) {
            goto LA4;
        }
    L8E:;
        out->mScale = original->mScale;
        out->mFlags |= 0x800;
        f32 scaleX = original->mScale.x;
        if (scaleX == original->mScale.y && scaleX == original->mScale.z) {
            s32 uniformScaleFlags = newFlags | 0x400;
            newFlags = uniformScaleFlags;
            if (bits(original->mScale.x) == 0x3F800000) newFlags = uniformScaleFlags | 0x200;
        }
    }
LA4:;
    s32 finalFlags = newFlags;
    updateIgnoreFlags(out);
    out->setIdentityFlags(finalFlags);
    return out;
}

void* nw::gfx::TransformAnimEvaluator::getResult(void* out, s32 memberIndex)
{
    return evaluateMember((nw::gfx::CalculatedTransform*)out, memberIndex, true);
}

bool nw::gfx::CalculatedTransformArray::resize(s32 num)
{
    nw::gfx::CalculatedTransform* newEnd;
    s32 isEnough = 1;
    nw::gfx::CalculatedTransform* begin = mBegin;
    s32 usedSize = (s32)((u8*)mEnd + -(s32)begin);
    if (num >= usedSize >> 6) {
        u32 capacity = mCapacity;
        s32 newNum = num;
        if ((s32)(capacity & 0x3FFFFFFF) < num) {
            if (mAllocator && (s32)(capacity >> 0x1E) == 1) {
                nw::os::IAllocator* allocator = mAllocator;
                s32 newMemory = vcall<s32>(allocator, 0x8, newNum << 6, 32);
                nw::gfx::CalculatedTransform* source = mBegin;
                nw::gfx::CalculatedTransform* sourceEnd = mEnd;
                s32 newBuffer = newMemory;
                s32 oldNum = 0;
                if (source != sourceEnd) {
                    s32 dest = newBuffer;
                    do {
                        if (dest != 0) {
                            nn::math::MTX34Copy((sead::Matrix34f*)dest, &source->mMtx);
                            copy<3>((void*)(dest + 0x30), &source->mScale);
                            field<s32>(dest, 0x3C) = source->mFlags;
                        }
                        source = (nw::gfx::CalculatedTransform*)((u8*)source + 0x40);
                        dest += 64;
                    } while (source != sourceEnd);
                    oldNum = (s32)((u8*)mEnd + -(s32)mBegin) >> 6;
                }
                nw::gfx::CalculatedTransform* begin3 = mBegin;
                if (begin3) {
                    nw::os::IAllocator* allocator2 = mAllocator;
                    vcall<void>(allocator2, 0xC, (s32)begin3);
                }
                mBegin = (nw::gfx::CalculatedTransform*)newBuffer;
                mEnd = (nw::gfx::CalculatedTransform*)(newBuffer + (oldNum << 6));
                mCapacity = mCapacity & (s32)0xC0000000 | newNum;
            } else {
                isEnough = 0;
                newNum = capacity & 0x3FFFFFFF;
            }
        }
        s32 i = (s32)((u8*)mEnd + -(s32)mBegin) >> 6;
        while (i < newNum) {
            nw::gfx::CalculatedTransform* begin4 = mBegin;
            nw::gfx::CalculatedTransform* element = &begin4[i];
            if (&begin4[i]) {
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
                nn::math::MTX34Copy(&element->mMtx, &sIdentityMtx34);
                element->mScale.x = 1.0f;
                element->mScale.y = 1.0f;
                element->mScale.z = 1.0f;
                element->mFlags = 0x801;
            }
            i++;
        }
        newEnd = &mBegin[newNum];
    } else {
        if (num < 0) {
            num = 0;
            isEnough = num;
        }
        s32 destroyIndex = num;
        if (num < usedSize >> 6) {
            do {
                destroyIndex++;
            } while (destroyIndex < usedSize >> 6);
        }
        newEnd = &begin[num];
    }
    mEnd = newEnd;
    return isEnough;
}
