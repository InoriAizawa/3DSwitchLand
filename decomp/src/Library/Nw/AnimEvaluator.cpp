#include "Library/Nw/ResAnimPtr.hpp"

#include "Library/Layout/CameraAxes.hpp"
#include "Library/Math/Ceil.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/AnimPrimitiveType.hpp"
#include "Library/Nw/AnimSharedCache.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/PlayPolicyLoop.hpp"
#include "Library/Nw/PlayPolicyOnetime.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/SinCosSample.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

nw::gfx::AnimEvaluator::AnimEvaluator(nw::os::IAllocator* allocator)
{
    mAllocator = allocator;
    mAnimGroup = NULL;
    mAnimType = 0;
    mAnimIndexAllocator = NULL;
    mAnimIndicesBegin = NULL;
    mAnimIndicesEnd = NULL;
    mAnimIndexCapacity = 0;
    mMemberIndexAllocator = NULL;
    mMemberIndicesBegin = NULL;
    mMemberIndicesEnd = NULL;
    mMemberIndexCapacity = 0;
    field<s32>(this, 0x30) = (s32)data_003D91E8;
    field<s32>(this, 0x34) = (s32)data_003D921C;
    mAnimFrameController.mLastFrame = 0.0f;
    mAnimFrameController.mFrame = 0.0f;
    mAnimFrameController.mStepFrame = 1.0f;
    mAnimFrameController.mStartFrame = 0.0f;
    mAnimFrameController.mEndFrame = 1.0f;
    mAnimFrameController.mUserData = NULL;
    mAnimFrameController.mPlayPolicy = (void*)&nw::gfx::playPolicyOnetime;
    mResAnim = NULL;
    mIsCacheDirty = true;
    mIsCacheSizeFixed = false;
    mIsUseSharedCache = false;
    mCacheBuffer = NULL;
    mSharedCache = NULL;
    mCacheAllocator = NULL;
    mCachesBegin = NULL;
    mCachesEnd = NULL;
    mCacheCapacity = 0;
}

s32 nw::gfx::AnimEvaluator::changeAnim(nw::anim::ResAnim* resAnim)
{
    s32 playPolicy;
    nw::gfx::AnimResult* cache;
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
        if (loopMode != 1) goto L16;
        playPolicy = (s32)&nw::gfx::playPolicyLoop;
    }
    mAnimFrameController.mPlayPolicy = (void*)playPolicy;
L16:;
    mIsCacheDirty = true;
    nw::gfx::AnimGroup* animGroup = mAnimGroup;
    release();
    s32 bindResult = tryBind(animGroup);
    s32 memberNum = resAnim->mMemberNum;
    s32 result = bindResult;
    nw::gfx::AnimResult** cachesBegin = mCachesBegin;
    if (memberNum >= (s32)((u8*)mCachesEnd + -(s32)cachesBegin) >> 2) {
        u32 cacheCapacity = mCacheCapacity;
        if ((s32)(cacheCapacity & 0x3FFFFFFF) < memberNum) {
            nw::os::IAllocator* cacheAllocator = mCacheAllocator;
            if (cacheAllocator && (s32)(cacheCapacity >> 0x1E) == 1) {
                s32 newCaches = vcall<s32>(cacheAllocator, 0x8, memberNum << 2, 32, (s32)cacheAllocator);
                nw::gfx::AnimResult** oldCache = mCachesBegin;
                nw::gfx::AnimResult** cachesEnd = mCachesEnd;
                s32 cacheNum = 0;
                if (oldCache != cachesEnd) {
                    s32 newCache = newCaches;
                    do {
                        s32 newCachePtr = newCache;
                        if (newCachePtr != 0) cache = *oldCache;
                        oldCache = &oldCache[1];
                        if (newCachePtr != 0) field<s32>(newCache, 0x0) = (s32)cache;
                        newCache += 4;
                    } while (oldCache != cachesEnd);
                    cacheNum = (s32)((u8*)mCachesEnd + -(s32)mCachesBegin) >> 2;
                }
                nw::gfx::AnimResult** oldCachesBegin = mCachesBegin;
                if (oldCachesBegin) {
                    nw::os::IAllocator* oldCachesAllocator = mCacheAllocator;
                    vcall<void>(oldCachesAllocator, 0xC, (s32)oldCachesBegin, (s32)oldCachesAllocator);
                }
                mCachesBegin = (nw::gfx::AnimResult**)newCaches;
                mCachesEnd = (nw::gfx::AnimResult**)(newCaches + (cacheNum << 2));
                mCacheCapacity = mCacheCapacity & (s32)0xC0000000 | memberNum;
            } else {
                memberNum = cacheCapacity & 0x3FFFFFFF;
            }
        }
        mCachesEnd = &mCachesBegin[memberNum];
    } else {
        if (memberNum < 0) memberNum = 0;
        mCachesEnd = &cachesBegin[memberNum];
    }
    if (!mIsCacheSizeFixed) {
        nw::gfx::AnimResult* cacheBuffer = mCacheBuffer;
        if (cacheBuffer) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)cacheBuffer);
            mCacheBuffer = NULL;
            if (resAnim->mMemberNum != 0) {
                nw::os::IAllocator* bufferAllocator = mAllocator;
                mCacheBuffer = (nw::gfx::AnimResult*)vcall<s32>(bufferAllocator, 0x8, calcCacheSize(), 4);
                initCaches();
            }
        }
    }
    return result;
}

void nw::gfx::AnimEvaluator::updateCache()
{
    updateCacheIfDirty();
}

void nw::gfx::AnimEvaluator::updateCacheIfDirty()
{
    if (mIsCacheDirty) {
        if (!mCacheBuffer) {
            if (mIsUseSharedCache) {
                nw::gfx::AnimSharedCache* sharedCache = mSharedCache;
                if (sharedCache && (sharedCache->mIsDirty || mAnimFrameController.mFrame != sharedCache->mFrame || mAnimFrameController.mStepFrame != sharedCache->mStepFrame)) {
                    s32 memberNum = mResAnim->mMemberNum;
                    for (s32 i = 0; i < memberNum; i++) {
                        nw::gfx::AnimResult* sharedResult = mCachesBegin[i];
                        sharedResult->mFlags = 0;
                        s32 sharedIndex = mMemberIndicesBegin[i];
                        if (sharedIndex != sNotFoundIndex) getResult(sharedResult, sharedIndex);
                    }
                    mSharedCache->mFrame = mAnimFrameController.mFrame;
                    mSharedCache->mStepFrame = mAnimFrameController.mStepFrame;
                    mSharedCache->mIsDirty = false;
                }
            }
        } else {
            s32 memberNumOwn = mResAnim->mMemberNum;
            for (s32 j = 0; j < memberNumOwn; j++) {
                nw::gfx::AnimResult* result_ = mCachesBegin[j];
                result_->mFlags = 0;
                s32 memberIndex = mMemberIndicesBegin[j];
                if (memberIndex != sNotFoundIndex) getResult(result_, memberIndex);
            }
        }
    }
    mIsCacheDirty = false;
}

// Gives every member its place in the buffer.
void nw::gfx::AnimEvaluator::initCaches()
{
    nw::anim::ResMemberAnimPtr resMemberAnimPtr;
    nw::gfx::AnimResult* result = mCacheBuffer;
    s32 memberIndex = 0;
    s32 memberNum = mResAnim->mMemberNum;
    if (memberNum > 0) {
        do {
            mCachesBegin[memberIndex] = result;
            nw::anim::ResAnim* resAnim = mResAnim;
            s32 membersOffset = resAnim->mMembersOffset;
            s32 members = (s32)(membersOffset == 0 ? NULL : (u8*)resAnim + membersOffset + 0x1C);
            if (members != 0) {
                s32 memberEntry = members + (memberIndex << 4);
                s32 memberOffset = field<s32>(memberEntry, 0x28);
                members = memberOffset == 0 ? 0 : memberEntry + memberOffset + 0x28;
            }
            resMemberAnimPtr.mAnim = (nw::anim::ResMemberAnim*)members;
            memberIndex++;
            result = (nw::gfx::AnimResult*)((u8*)result + (resMemberAnimPtr.getValueSize() + 0xB & ~3));
        } while (memberIndex < memberNum);
    }
}

s32 nw::gfx::AnimEvaluator::calcCacheSize()
{
    return ((nw::anim::ResAnimPtr*)&mResAnim)->calcCacheBufferSize();
}

s32 nw::anim::ResAnimPtr::calcCacheBufferSize()
{
    nw::anim::ResMemberAnimPtr resMemberAnimPtr;
    s32 bufferSize = 0;
    s32 zero_ = bufferSize;
    s32 memberIndex = bufferSize;
    s32 memberNum = mAnim->mMemberNum;
    if (memberNum > 0) {
        do {
            nw::anim::ResAnim* anim = mAnim;
            s32 membersOffset = anim->mMembersOffset;
            s32 members = (s32)(membersOffset == 0 ? (u8*)(void*)zero_ : (u8*)anim + membersOffset + 0x1C);
            if (members != 0) {
                s32 memberEntry = members + (memberIndex << 4);
                s32 memberOffset = field<s32>(memberEntry, 0x28);
                members = memberOffset == 0 ? zero_ : memberEntry + memberOffset + 0x28;
            }
            resMemberAnimPtr.mAnim = (nw::anim::ResMemberAnim*)members;
            memberIndex++;
            bufferSize = bufferSize + (resMemberAnimPtr.getValueSize() + 0xB & ~3);
        } while (memberIndex < memberNum);
    }
    return bufferSize;
}

nw::gfx::AnimEvaluator::~AnimEvaluator()
{
    if (!mIsCacheSizeFixed) {
        nw::gfx::AnimResult* cacheBuffer = mCacheBuffer;
        if (cacheBuffer) {
            nw::os::IAllocator* allocator = mAllocator;
            vcall<void>(allocator, 0xC, (s32)cacheBuffer);
        }
    }
    mCachesEnd = mCachesBegin;
    nw::os::IAllocator* cacheAllocator = mCacheAllocator;
    if (cacheAllocator) {
        nw::gfx::AnimResult** cachesBegin = mCachesBegin;
        if (cachesBegin) vcall<void>(cacheAllocator, 0xC, (s32)cachesBegin);
    }
}

s32 nw::anim::ResFloatCurve::evaluateInt(f32 frame)
{
    f32 wrappedFrame = wrapFrame(frame);
    u32 flags = mFlags;
    if ((s32)(flags & 1) == 0) return ((s32 (*)(s32, f32))sSegmentFuncs[((flags & 0x38) >> 3) + 24])((s32)&mSegmentNum, wrappedFrame);
    return mSegmentNum;
}

bool nw::anim::ResFloatCurve::evaluateBool(f32 frame)
{
    s32 isOn;
    f32 wrappedFrameTmp = wrapFrame(frame);
    u32 flags = mFlags;
    f32 wrappedFrame = wrappedFrameTmp;
    if ((s32)(flags & 1) != 0) {
        isOn = (flags & 2) >> 1;
    } else {
        if ((s32)(flags & 4) == 0) {
            s32 evaluated = ((s32 (*)(s32, f32))sSegmentFuncs[((flags & 0x38) >> 3) + 24])((s32)&mSegmentNum, wrappedFrame);
            if (evaluated != 0) evaluated = 1;
            return evaluated;
        }
        f32 framePos = wrappedFrame - mStartFrame;
        if (mEndFrame == wrappedFrame) framePos = ceilF(framePos);
        isOn = lsr(field<u8>(this, ((u32)toUInt(framePos) >> 3) + 0x10), toUInt(framePos) & 7) & 1;
    }
    return isOn;
}

bool nw::gfx::AnimEvaluator::hasMemberAnim(s32 memberIndex)
{
    s32 animIndex = mAnimIndicesBegin[memberIndex];
    s32 notFoundIndex = sNotFoundIndex;
    return animIndex == notFoundIndex ? animIndex - notFoundIndex : 1;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::AnimEvaluator::getRuntimeTypeInfo()
{
    return &sAnimEvaluatorTypeInfo;
}

void* nw::gfx::AnimEvaluator::getResult(void* out, s32 memberIndex)
{
    nw::anim::ResMemberAnimPtr cachedAnimPtr;
    nw::anim::ResMemberAnimPtr resMemberAnimPtr;
    nw::gfx::AnimResult* result = (nw::gfx::AnimResult*)hasMemberAnim(memberIndex);
    if (result) {
        nw::gfx::AnimGroup* animGroup = mAnimGroup;
        s32 memberAnim = 0;
        nw::anim::ResAnimGroup* resAnimGroup = animGroup->mResAnimGroup;
        s32 membersOffset = resAnimGroup->mMembersOffset;
        s32 groupMembers = (s32)(membersOffset == 0 ? (u8*)(void*)memberAnim : (u8*)resAnimGroup + membersOffset + 0x14);
        if (groupMembers != 0) {
            s32 groupMemberEntry = groupMembers + (memberIndex << 4);
            s32 groupMemberOffset = field<s32>(groupMemberEntry, 0x28);
            groupMembers = groupMemberOffset == 0 ? memberAnim : groupMemberEntry + groupMemberOffset + 0x28;
        }
        void* blendOperation = animGroup->mBlendOperationsBegin[field<s32>(groupMembers, 0xC)];
        s32 animIndex = mAnimIndicesBegin[memberIndex];
        if (!mCacheBuffer || mIsCacheDirty) {
            nw::anim::ResAnim* resAnim = mResAnim;
            s32 animsOffset = resAnim->mMembersOffset;
            s32 anims = (s32)(animsOffset == 0 ? (u8*)(void*)memberAnim : (u8*)resAnim + animsOffset + 0x1C);
            if (anims == 0) {
                memberAnim = 0;
            } else {
                s32 animEntry = anims + (animIndex << 4);
                s32 animOffset = field<s32>(animEntry, 0x28);
                if (animOffset != 0) memberAnim = animOffset + animEntry + 0x28;
            }
            resMemberAnimPtr.mAnim = (nw::anim::ResMemberAnim*)memberAnim;
            void** originalValues = animGroup->mOriginalValues;
            f32 frame = mAnimFrameController.mFrame;
            s32 originalValuesSize = (s32)((u8*)animGroup->mOriginalValuesEnd + -(s32)originalValues);
            void* originalValue = (void*)(originalValuesSize >> 2);
            if (originalValue) originalValue = originalValues[memberIndex];
            if (!blendOperation) {
                resMemberAnimPtr.evaluate(out, 0, (nw::math::Transform3*)originalValue, frame);
            } else {
                field<s32>(out, 0x4) = resMemberAnimPtr.evaluate((u8*)out + 0x8, field<s32>(out, 0x4), (nw::math::Transform3*)originalValue, frame);
            }
            return out;
        }
        if (blendOperation) {
            result = mCachesBegin[animIndex];
        } else {
            nw::anim::ResAnim* cachedAnim = mResAnim;
            s32 cachedAnimsOffset = cachedAnim->mMembersOffset;
            s32 cachedAnims = (s32)(cachedAnimsOffset == 0 ? (u8*)(void*)memberAnim : (u8*)cachedAnim + cachedAnimsOffset + 0x1C);
            if (cachedAnims == 0) {
                memberAnim = 0;
            } else {
                s32 cachedAnimEntry = cachedAnims + (animIndex << 4);
                s32 cachedAnimOffset = field<s32>(cachedAnimEntry, 0x28);
                if (cachedAnimOffset != 0) memberAnim = cachedAnimOffset + cachedAnimEntry + 0x28;
            }
            cachedAnimPtr.mAnim = (nw::anim::ResMemberAnim*)memberAnim;
            cachedAnimPtr.copyResult(out, mCachesBegin[animIndex]);
            result = (nw::gfx::AnimResult*)out;
        }
    }
    return result;
}

u32 nw::anim::ResMemberAnimPtr::evaluateVector3(sead::Vector3f* out, u32 flags, f32 frame)
{
    f32 valueX;
    f32 valueY;
    f32 valueZ;
    u32 setFlags = flags;
    nw::anim::ResMemberAnim* anim = mAnim;
    u32 animFlags = anim->mFlags;
    if ((s32)(animFlags & 8) == 0) {
        if ((s32)(animFlags & 1) != 0) {
            valueX = anim->mValues[0];
        } else {
            s32 curveOffsetX = bits(anim->mValues[0]);
            valueX = (curveOffsetX == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + curveOffsetX + 0xC))->evaluate(frame);
        }
        out->x = valueX;
        setFlags |= 1;
    }
    if ((s32)(animFlags & 16) == 0) {
        nw::anim::ResMemberAnim* animY = mAnim;
        if ((s32)(animY->mFlags & 2) != 0) {
            valueY = animY->mValues[1];
        } else {
            s32 curveOffsetY = bits(animY->mValues[1]);
            valueY = (curveOffsetY == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)animY + curveOffsetY + 0x10))->evaluate(frame);
        }
        out->y = valueY;
        setFlags |= 2;
    }
    if ((s32)(animFlags & 32) == 0) {
        nw::anim::ResMemberAnim* animZ = mAnim;
        if ((s32)(animZ->mFlags & 4) != 0) {
            valueZ = animZ->mValues[2];
        } else {
            s32 curveOffsetZ = bits(animZ->mValues[2]);
            valueZ = (curveOffsetZ == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)animZ + curveOffsetZ + 0x14))->evaluate(frame);
        }
        out->z = valueZ;
        setFlags |= 4;
    }
    return setFlags;
}

s32 nw::anim::ResMemberAnimPtr::getValueSize()
{
    switch (mAnim->mPrimitiveType) {
    case cAnimPrimitiveType_Float: case cAnimPrimitiveType_Int: case cAnimPrimitiveType_Texture:
        return 4;
    case cAnimPrimitiveType_Bool:
        return 1;
    case cAnimPrimitiveType_Vector2:
        return 8;
    case cAnimPrimitiveType_Vector3:
        return 0xC;
    case cAnimPrimitiveType_Transform:
        return 64;
    case cAnimPrimitiveType_RgbaColor:
        return 16;
    default:
        return 0;
    }
}

void nw::anim::ResMemberAnimPtr::copyResult(void* out, void* result)
{
    s32 value;
    u32 vector2Flags;
    u32 vector3Flags;
    u32 colorFlags;
    s32 textureOffset;
    s32 texture;
    nw::anim::ResMemberAnim* anim = mAnim;
    switch (anim->mPrimitiveType) {
    case cAnimPrimitiveType_Float:
        field<f32>(out, 0x0) = field<f32>(result, 0x0);
        return;
    case cAnimPrimitiveType_Int:
        value = field<s32>(result, 0x0);
        break;
    case cAnimPrimitiveType_Bool:
        field<u8>(out, 0x0) = field<u8>(result, 0x0);
        return;
    case cAnimPrimitiveType_Vector2:
        vector2Flags = anim->mFlags;
        if ((s32)(vector2Flags & 4) == 0) field<f32>(out, 0x0) = field<f32>(result, 0x0);
        if ((s32)(vector2Flags & 8) == 0) field<f32>(out, 0x4) = field<f32>(result, 0x4);
        return;
    case cAnimPrimitiveType_Vector3:
        vector3Flags = anim->mFlags;
        if ((s32)(vector3Flags & 8) == 0) field<f32>(out, 0x0) = field<f32>(result, 0x0);
        if ((s32)(vector3Flags & 16) == 0) field<f32>(out, 0x4) = field<f32>(result, 0x4);
        if ((s32)(vector3Flags & 32) == 0) field<f32>(out, 0x8) = field<f32>(result, 0x8);
        return;
    case cAnimPrimitiveType_Transform:
        copy<4>(out, result);
        copy<4>((u8*)out + 0x10, (u8*)result + 0x10);
        copy<4>((u8*)out + 0x20, (u8*)result + 0x20);
        copy<4>((u8*)out + 0x30, (u8*)result + 0x30);
        return;
    case cAnimPrimitiveType_RgbaColor:
        colorFlags = anim->mFlags;
        if ((s32)(colorFlags & 16) == 0) field<f32>(out, 0x0) = field<f32>(result, 0x0);
        if ((s32)(colorFlags & 32) == 0) field<f32>(out, 0x4) = field<f32>(result, 0x4);
        if ((s32)(colorFlags & 64) == 0) field<f32>(out, 0x8) = field<f32>(result, 0x8);
        if ((s32)(colorFlags & 128) == 0) field<f32>(out, 0xC) = field<f32>(result, 0xC);
        return;
    case cAnimPrimitiveType_Texture:
        textureOffset = field<s32>(result, 0x0);
        texture = (s32)(textureOffset == 0 ? NULL : (u8*)result + textureOffset);
        if (texture == 0) {
            field<s32>(out, 0x0) = 0;
            return;
        }
        value = texture - (s32)out;
        break;
    default:
        return;
    }
    field<s32>(out, 0x0) = value;
    return;
}

// Returns the flags with those of the components that it has set.
u32 nw::anim::ResMemberAnimPtr::evaluate(void* out, u32 flags, nw::math::Transform3* original, f32 frame)
{
    u32 partFlags;
    f32 indexValue;
    s32 textureIndex;
    nw::anim::ResMemberAnim* textureAnim;
    s32 texturesOffset;
    s32 textureEntry;
    s32 textureOffset;
    s32 texture;
    u32 floatFlags;
    f32 floatValue;
    u32 singleFlags;
    s32 intValue;
    u32 boolAnimFlags;
    s32 boolValue;
    u32 vector2AnimFlags;
    f32 valueX;
    nw::anim::ResMemberAnim* animY;
    f32 valueY;
    u32 resultFlags = flags;
    nw::anim::ResMemberAnim* anim = mAnim;
    switch (anim->mPrimitiveType) {
    case cAnimPrimitiveType_Float:
        floatFlags = resultFlags;
        if ((s32)(anim->mFlags & 1) != 0) {
            floatValue = anim->mValues[0];
        } else {
            s32 floatCurveOffset = bits(anim->mValues[0]);
            floatValue = (floatCurveOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + floatCurveOffset + 0xC))->evaluate(frame);
        }
        field<f32>(out, 0x0) = floatValue;
        resultFlags = floatFlags | 1;
        return resultFlags;
    case cAnimPrimitiveType_Int:
        singleFlags = resultFlags;
        if ((s32)(anim->mFlags & 1) != 0) {
            intValue = bits(anim->mValues[0]);
        } else {
            s32 intCurveOffset = bits(anim->mValues[0]);
            intValue = (intCurveOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + intCurveOffset + 0xC))->evaluateInt(frame);
        }
        field<s32>(out, 0x0) = intValue;
        break;
    case cAnimPrimitiveType_Bool:
        singleFlags = resultFlags;
        boolAnimFlags = anim->mFlags;
        if ((s32)(boolAnimFlags & 1) != 0) {
            boolValue = (boolAnimFlags & 2) >> 1;
        } else {
            s32 boolCurveOffset = bits(anim->mValues[0]);
            boolValue = (boolCurveOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + boolCurveOffset + 0xC))->evaluateBool(frame);
        }
        field<u8>(out, 0x0) = boolValue;
        break;
    case cAnimPrimitiveType_Vector2:
        vector2AnimFlags = anim->mFlags;
        partFlags = resultFlags;
        if ((s32)(vector2AnimFlags & 4) == 0) {
            if ((s32)(vector2AnimFlags & 1) != 0) {
                valueX = anim->mValues[0];
            } else {
                s32 curveOffsetX = bits(anim->mValues[0]);
                valueX = (curveOffsetX == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + curveOffsetX + 0xC))->evaluate(frame);
            }
            field<f32>(out, 0x0) = valueX;
            partFlags |= 1;
        }
        if ((s32)(vector2AnimFlags & 8) != 0) return partFlags;
        animY = mAnim;
        if ((s32)(animY->mFlags & 2) != 0) {
            valueY = animY->mValues[1];
        } else {
            s32 curveOffsetY = bits(animY->mValues[1]);
            valueY = (curveOffsetY == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)animY + curveOffsetY + 0x10))->evaluate(frame);
        }
        field<f32>(out, 0x4) = valueY;
        partFlags |= 2;
        return partFlags;
    case cAnimPrimitiveType_Vector3:
        return evaluateVector3((sead::Vector3f*)out, resultFlags, frame);
    case cAnimPrimitiveType_Transform:
        return evaluateTransform((nw::gfx::CalculatedTransform*)out, resultFlags, original, frame);
    case cAnimPrimitiveType_RgbaColor:
        return evaluateRgbaColor((sead::Color4f*)out, resultFlags, frame);
    case cAnimPrimitiveType_Texture:
        partFlags = resultFlags;
        if ((s32)(anim->mFlags & 1) != 0) {
            indexValue = anim->mValues[0];
        } else {
            s32 indexCurveOffset = bits(anim->mValues[0]);
            indexValue = (indexCurveOffset == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + indexCurveOffset + 0xC))->evaluate(frame);
        }
        textureIndex = toInt(indexValue);
        if (textureIndex < 0) return partFlags;
        textureAnim = mAnim;
        if (bits(textureAnim->mValues[1]) <= textureIndex) return partFlags;
        texturesOffset = bits(textureAnim->mValues[2]);
        partFlags |= 1;
        textureEntry = (s32)(texturesOffset == 0 ? NULL : (u8*)textureAnim + texturesOffset + 0x14) + (textureIndex << 2);
        textureOffset = field<s32>(textureEntry, 0x0);
        texture = textureOffset == 0 ? 0 : textureEntry + textureOffset;
        if (texture != 0) {
            field<s32>(out, 0x0) = texture - (s32)out;
            return partFlags;
        }
        field<s32>(out, 0x0) = 0;
        return partFlags;
    default:
        return resultFlags;
    }
    return singleFlags | 1;
}

u32 nw::anim::ResMemberAnimPtr::evaluateRgbaColor(sead::Color4f* out, u32 flags, f32 frame)
{
    f32 valueR;
    f32 valueG;
    f32 valueB;
    f32 valueA;
    u32 setFlags = flags;
    nw::anim::ResMemberAnim* anim = mAnim;
    u32 animFlags = anim->mFlags;
    if ((s32)(animFlags & 16) == 0) {
        if ((s32)(animFlags & 1) != 0) {
            valueR = anim->mValues[0];
        } else {
            s32 curveOffsetR = bits(anim->mValues[0]);
            valueR = (curveOffsetR == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + curveOffsetR + 0xC))->evaluate(frame);
        }
        out->r = valueR;
        setFlags |= 1;
    }
    if ((s32)(animFlags & 32) == 0) {
        nw::anim::ResMemberAnim* animG = mAnim;
        if ((s32)(animG->mFlags & 2) != 0) {
            valueG = animG->mValues[1];
        } else {
            s32 curveOffsetG = bits(animG->mValues[1]);
            valueG = (curveOffsetG == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)animG + curveOffsetG + 0x10))->evaluate(frame);
        }
        out->g = valueG;
        setFlags |= 2;
    }
    if ((s32)(animFlags & 64) == 0) {
        nw::anim::ResMemberAnim* animB = mAnim;
        if ((s32)(animB->mFlags & 4) != 0) {
            valueB = animB->mValues[2];
        } else {
            s32 curveOffsetB = bits(animB->mValues[2]);
            valueB = (curveOffsetB == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)animB + curveOffsetB + 0x14))->evaluate(frame);
        }
        out->b = valueB;
        setFlags |= 4;
    }
    if ((s32)(animFlags & 128) == 0) {
        nw::anim::ResMemberAnim* animA = mAnim;
        if ((s32)(animA->mFlags & 8) != 0) {
            valueA = animA->mValues[3];
        } else {
            s32 curveOffsetA = bits(animA->mValues[3]);
            valueA = (curveOffsetA == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)animA + curveOffsetA + 0x18))->evaluate(frame);
        }
        out->a = valueA;
        setFlags |= 8;
    }
    return setFlags;
}

u32 nw::anim::ResMemberAnimPtr::evaluateTransform(nw::gfx::CalculatedTransform* out, u32 flags, nw::math::Transform3* original, f32 frame)
{
    f32 rotateZ;
    f32 translateX;
    f32 scaleX;
    f32 translateY;
    f32 translateZ;
    f32 scaleY;
    f32 scaleZ;
    f32 rotateX;
    f32 rotateY;
    nw::anim::ResMemberAnim* anim = mAnim;
    u32 animFlags = anim->mFlags;
    if ((s32)(animFlags & 0x10000) != 0) {
        scaleX = original->mScale.x;
    } else if ((s32)(animFlags & 64) != 0) {
        scaleX = anim->mValues[0];
    } else {
        s32 scaleOffsetX = bits(anim->mValues[0]);
        scaleX = (scaleOffsetX == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)anim + scaleOffsetX + 0xC))->evaluate(frame);
    }
    f32 outScaleX = scaleX;
    if ((s32)(animFlags & 0x20000) != 0) {
        scaleY = original->mScale.y;
    } else {
        nw::anim::ResMemberAnim* scaleAnimY = mAnim;
        if ((s32)(scaleAnimY->mFlags & 128) != 0) {
            scaleY = scaleAnimY->mValues[1];
        } else {
            s32 scaleOffsetY = bits(scaleAnimY->mValues[1]);
            scaleY = (scaleOffsetY == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)scaleAnimY + scaleOffsetY + 0x10))->evaluate(frame);
        }
    }
    f32 outScaleY = scaleY;
    if ((s32)(animFlags & 0x40000) != 0) {
        scaleZ = original->mScale.z;
    } else {
        nw::anim::ResMemberAnim* scaleAnimZ = mAnim;
        if ((s32)(scaleAnimZ->mFlags & 0x100) != 0) {
            scaleZ = scaleAnimZ->mValues[2];
        } else {
            s32 scaleOffsetZ = bits(scaleAnimZ->mValues[2]);
            scaleZ = (scaleOffsetZ == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)scaleAnimZ + scaleOffsetZ + 0x14))->evaluate(frame);
        }
    }
    f32 outScaleZ = scaleZ;
    if ((s32)(animFlags & 0x80000) != 0) {
        rotateX = original->mRotate.x;
    } else {
        nw::anim::ResMemberAnim* rotateAnimX = mAnim;
        if ((s32)(rotateAnimX->mFlags & 0x200) != 0) {
            rotateX = rotateAnimX->mValues[3];
        } else {
            s32 rotateOffsetX = bits(rotateAnimX->mValues[3]);
            rotateX = (rotateOffsetX == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)rotateAnimX + rotateOffsetX + 0x18))->evaluate(frame);
        }
    }
    f32 angleX = rotateX;
    if ((s32)(animFlags & 0x100000) != 0) {
        rotateY = original->mRotate.y;
    } else {
        nw::anim::ResMemberAnim* rotateAnimY = mAnim;
        if ((s32)(rotateAnimY->mFlags & 0x400) != 0) {
            rotateY = rotateAnimY->mValues[4];
        } else {
            s32 rotateOffsetY = bits(rotateAnimY->mValues[4]);
            rotateY = (rotateOffsetY == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)rotateAnimY + rotateOffsetY + 0x1C))->evaluate(frame);
        }
    }
    f32 angleY = rotateY;
    if ((s32)(animFlags & 0x200000) != 0) {
        rotateZ = original->mRotate.z;
    } else {
        nw::anim::ResMemberAnim* rotateAnimZ = mAnim;
        if ((s32)(rotateAnimZ->mFlags & 0x800) != 0) {
            rotateZ = rotateAnimZ->mValues[5];
        } else {
            s32 rotateOffsetZ = bits(rotateAnimZ->mValues[5]);
            rotateZ = (rotateOffsetZ == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)rotateAnimZ + rotateOffsetZ + 0x20))->evaluate(frame);
        }
    }
    f32 angleZ = rotateZ;
    if ((s32)(animFlags & 0x800000) != 0) {
        translateX = original->mTranslate.x;
    } else {
        nw::anim::ResMemberAnim* translateAnimX = mAnim;
        if ((s32)(translateAnimX->mFlags & 0x2000) != 0) {
            translateX = translateAnimX->mValues[7];
        } else {
            s32 translateOffsetX = bits(translateAnimX->mValues[7]);
            translateX = (translateOffsetX == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)translateAnimX + translateOffsetX + 0x28))->evaluate(frame);
        }
    }
    f32 outTranslateX = translateX;
    if ((s32)(animFlags & 0x1000000) != 0) {
        translateY = original->mTranslate.y;
    } else {
        nw::anim::ResMemberAnim* translateAnimY = mAnim;
        if ((s32)(translateAnimY->mFlags & 0x4000) != 0) {
            translateY = translateAnimY->mValues[8];
        } else {
            s32 translateOffsetY = bits(translateAnimY->mValues[8]);
            translateY = (translateOffsetY == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)translateAnimY + translateOffsetY + 0x2C))->evaluate(frame);
        }
    }
    f32 outTranslateY = translateY;
    if ((s32)(animFlags & 0x2000000) != 0) {
        translateZ = original->mTranslate.z;
    } else {
        nw::anim::ResMemberAnim* translateAnimZ = mAnim;
        if ((s32)(translateAnimZ->mFlags & 0x8000) != 0) {
            translateZ = translateAnimZ->mValues[9];
        } else {
            s32 translateOffsetZ = bits(translateAnimZ->mValues[9]);
            translateZ = (translateOffsetZ == 0 ? NULL : (nw::anim::ResFloatCurve*)((u8*)translateAnimZ + translateOffsetZ + 0x30))->evaluate(frame);
        }
    }
    f32 outTranslateZ = translateZ;
    if (out) {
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
        nn::math::MTX34Copy(&out->mMtx, &sIdentityMtx34);
        out->mScale.x = 1.0f;
        out->mScale.y = 1.0f;
        out->mScale.z = 1.0f;
        out->mFlags = 0x801;
    }
    out->mScale.x = outScaleX;
    out->mScale.y = outScaleY;
    out->mScale.z = outScaleZ;
    f32 tableAngleX = angleX * 40.743664f;
    f32 tableAngleZ = angleZ * 40.743664f;
    f32 tableAngleY = angleY * 40.743664f;
    f32 absAngleX = __builtin_fabsf(tableAngleX);
    s32 isNegativeX = !(tableAngleX < 0.0f) ? 0 : 1;
    f32 absAngleY = __builtin_fabsf(tableAngleY);
    s32 isNegativeY = !(tableAngleY < 0.0f) ? 0 : 1;
    f32 absAngleZ = __builtin_fabsf(tableAngleZ);
    while (absAngleX >= 65536.0f) {
        absAngleX -= 65536.0f;
    }
    while (absAngleY >= 65536.0f) {
        absAngleY -= 65536.0f;
    }
    while (absAngleZ >= 65536.0f) {
        absAngleZ -= 65536.0f;
    }
    nw::math::SinCosSample* sampleX = &sNwSinCosTable[(u8)(u16)toUInt(absAngleX)];
    f32 fractionX = absAngleX - (f32)(u32)(u16)toUInt(absAngleX);
    f32 fractionZ = absAngleZ - (f32)(u32)(u16)toUInt(absAngleZ);
    f32 fractionY = absAngleY - (f32)(u32)(u16)toUInt(absAngleY);
    nw::math::SinCosSample* sampleY = &sNwSinCosTable[(u8)(u16)toUInt(absAngleY)];
    f32 cosX = sampleX->mCos + fractionX * sampleX->mCosDelta;
    f32 sinX = sampleX->mSin + fractionX * sampleX->mSinDelta;
    nw::math::SinCosSample* sampleZ = &sNwSinCosTable[(u8)(u16)toUInt(absAngleZ)];
    f32 sinY = sampleY->mSin + fractionY * sampleY->mSinDelta;
    f32 cosY = sampleY->mCos + fractionY * sampleY->mCosDelta;
    f32 cosZStart = sampleZ->mCos;
    f32 cosZDelta = sampleZ->mCosDelta;
    f32 sinZ = sampleZ->mSin + fractionZ * sampleZ->mSinDelta;
    if (isNegativeX != 0) sinX = -sinX;
    f32 cosZ = cosZStart + fractionZ * cosZDelta;
    if (isNegativeY != 0) sinY = -sinY;
    s32 isNegativeZ = !(tableAngleZ < 0.0f) ? 0 : 1;
    f32 sinXCosY = sinX * cosY;
    if (isNegativeZ != 0) sinZ = -sinZ;
    out->mMtx.m[0][0] = cosZ * cosY;
    out->mMtx.m[1][0] = sinZ * cosY;
    out->mMtx.m[2][1] = sinXCosY;
    out->mMtx.m[2][2] = cosX * cosY;
    out->mMtx.m[0][1] = sinX * cosZ * sinY - cosX * sinZ;
    out->mMtx.m[1][2] = cosX * sinZ * sinY - sinX * cosZ;
    out->mMtx.m[0][2] = sinX * sinZ + cosX * cosZ * sinY;
    out->mMtx.m[1][1] = cosX * cosZ + sinX * sinZ * sinY;
    out->mMtx.m[2][0] = -sinY;
    out->mMtx.m[0][3] = 0.0f;
    out->mMtx.m[1][3] = 0.0f;
    out->mMtx.m[2][3] = 0.0f;
    out->mMtx.m[0][3] = outTranslateX;
    out->mMtx.m[1][3] = outTranslateY;
    out->mMtx.m[2][3] = outTranslateZ;
    s32 outFlags = out->mFlags | 0x800;
    out->mFlags = outFlags;
    if ((8 & ~outFlags) != 0) {
        out->mFlags = outFlags & ~0x600;
        f32 uniformScale = out->mScale.x;
        if (uniformScale == out->mScale.y && uniformScale == out->mScale.z) {
            s32 uniformFlags = outFlags & ~0x600 | 0x400;
            out->mFlags = uniformFlags;
            if (bits(uniformScale) == 0x3F800000) out->mFlags = uniformFlags | 0x200;
        }
    }
    out->updateRotateIdentityFlagByDiagonal();
    out->updateTranslateZeroFlag();
    out->updateIdentityFlags();
    return flags;
}
