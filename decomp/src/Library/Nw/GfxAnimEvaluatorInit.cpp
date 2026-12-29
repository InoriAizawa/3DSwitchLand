#include "Library/Nw/GfxAnimEvaluatorInit.hpp"

#include "Library/Model/IAllocator.hpp"
#include "Library/Nw/AnimEvaluator.hpp"
#include "Library/Nw/PlayPolicyLoop.hpp"
#include "Library/Nw/PlayPolicyOnetime.hpp"
#include "Library/Nw/ResAnimPtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::gfx::AnimEvaluator::initialize(nw::anim::ResAnim** resAnim, s32 maxMemberNum, s32 maxAnimMemberNum, bool isAllocCache)
{
    s32 newArray[4];
    s32 newCacheArray[4];
    nw::gfx::AnimResult* cachesBegin22;
    s32 playPolicy;
    s32 finalResult;
    nw::anim::ResAnim* animData = *resAnim;
    mResAnim = animData;
    mAnimFrameController.mStepFrame = 1.0f;
    s32 result = 0;
    mAnimFrameController.mStartFrame = 0.0f;
    mAnimFrameController.mEndFrame = animData->mFrameNum;
    mAnimFrameController.mLastFrame = 0.0f;
    mAnimFrameController.mFrame = 0.0f;
    u8 loopMode = animData->mLoopMode;
    if (loopMode == 0) {
        playPolicy = (s32)&nw::gfx::playPolicyOnetime;
    } else {
        if (loopMode != 1) goto L1B;
        playPolicy = (s32)&nw::gfx::playPolicyLoop;
    }
    mAnimFrameController.mPlayPolicy = (void*)playPolicy;
L1B:;
    mIsCacheDirty = true;
    nw::os::IAllocator* allocator = mAllocator;
    s32 animIndices = vcall<s32>(allocator, 0x8, maxMemberNum << 2, 4);
    if (animIndices == 0) result = (s32)(s32)0x80000000;
    if ((result & (s32)0x80000000) >= 0) {
        nw::os::IAllocator* allocator2 = mAllocator;
        field<s32>(newArray, 0x4) = animIndices;
        field<s32>(newArray, 0x8) = animIndices;
        s32 v5 = (field<s32>(newArray, 0xC) & (s32)0xC0000000 | maxMemberNum) & 0x3FFFFFFF;
        field<s32>(newArray, 0x0) = (s32)allocator2;
        field<s32>(newArray, 0xC) = v5;
        if ((u32)(s32)&mAnimIndexAllocator != (u32)(s32)newArray) {
            s32 v6 = field<s32>(newArray, 0x4);
            s32 v7 = field<s32>(newArray, 0x8);
            s32 v8 = field<s32>(newArray, 0xC);
            field<s32>(newArray, 0x4) = (s32)mAnimIndicesBegin;
            s32 v9 = field<s32>(newArray, 0x0);
            field<s32>(newArray, 0x8) = (s32)mAnimIndicesEnd;
            field<s32>(newArray, 0xC) = mAnimIndexCapacity;
            field<s32>(newArray, 0x0) = (s32)mAnimIndexAllocator;
            mAnimIndicesBegin = (s32*)v6;
            mAnimIndicesEnd = (s32*)v7;
            mAnimIndexCapacity = v8;
            mAnimIndexAllocator = (nw::os::IAllocator*)v9;
        }
        field<s32>(newArray, 0x8) = field<s32>(newArray, 0x4);
        if (field<s32>(newArray, 0x0) != 0) {
            s32 v10 = field<s32>(newArray, 0x4);
            if (v10 != 0) {
                s32 v11 = field<s32>(newArray, 0x0);
                vcall<void>(v11, 0xC, v10);
            }
        }
        nw::os::IAllocator* allocator3 = mAllocator;
        s32 memberIndices = vcall<s32>(allocator3, 0x8, maxAnimMemberNum << 2, 4);
        if (memberIndices == 0) {
            result |= (s32)0x80000000;
            if ((result & (s32)0x80000000) < 0) goto L7E;
        }
        nw::os::IAllocator* allocator4 = mAllocator;
        field<s32>(newArray, 0x4) = memberIndices;
        field<s32>(newArray, 0x8) = memberIndices;
        s32 v16 = (field<s32>(newArray, 0xC) & (s32)0xC0000000 | maxAnimMemberNum) & 0x3FFFFFFF;
        field<s32>(newArray, 0x0) = (s32)allocator4;
        field<s32>(newArray, 0xC) = v16;
        if ((u32)(s32)&mMemberIndexAllocator != (u32)(s32)newArray) {
            s32 v17 = field<s32>(newArray, 0x4);
            s32 v18 = field<s32>(newArray, 0x8);
            s32 v19 = field<s32>(newArray, 0xC);
            field<s32>(newArray, 0x4) = (s32)mMemberIndicesBegin;
            s32 v20 = field<s32>(newArray, 0x0);
            field<s32>(newArray, 0x8) = (s32)mMemberIndicesEnd;
            field<s32>(newArray, 0xC) = mMemberIndexCapacity;
            field<s32>(newArray, 0x0) = (s32)mMemberIndexAllocator;
            mMemberIndicesBegin = (s32*)v17;
            mMemberIndicesEnd = (s32*)v18;
            mMemberIndexCapacity = v19;
            mMemberIndexAllocator = (nw::os::IAllocator*)v20;
        }
        field<s32>(newArray, 0x8) = field<s32>(newArray, 0x4);
        if (field<s32>(newArray, 0x0) != 0) {
            s32 v21 = field<s32>(newArray, 0x4);
            if (v21 != 0) {
                s32 v22 = field<s32>(newArray, 0x0);
                vcall<void>(v22, 0xC, v21);
            }
        }
    }
L7E:;
    if ((result & (s32)0x80000000) >= 0) {
        nw::os::IAllocator* allocator5 = mAllocator;
        s32 caches = vcall<s32>(allocator5, 0x8, maxAnimMemberNum << 2, 4);
        if (caches == 0) {
            result |= (s32)0x80000000;
            if ((result & (s32)0x80000000) < 0) goto L10E;
        }
        nw::os::IAllocator* allocator6 = mAllocator;
        field<s32>(newCacheArray, 0x4) = caches;
        field<s32>(newCacheArray, 0x8) = caches;
        s32 v27 = (field<s32>(newCacheArray, 0xC) & (s32)0xC0000000 | maxAnimMemberNum) & 0x3FFFFFFF;
        field<s32>(newCacheArray, 0x0) = (s32)allocator6;
        field<s32>(newCacheArray, 0xC) = v27;
        if ((u32)(s32)&mCacheAllocator != (u32)(s32)newCacheArray) {
            s32 v28 = field<s32>(newCacheArray, 0x4);
            s32 v29 = field<s32>(newCacheArray, 0x8);
            field<s32>(newCacheArray, 0x4) = (s32)mCachesBegin;
            s32 v30 = field<s32>(newCacheArray, 0xC);
            s32 v31 = field<s32>(newCacheArray, 0x0);
            field<s32>(newCacheArray, 0x8) = (s32)mCachesEnd;
            field<s32>(newCacheArray, 0xC) = mCacheCapacity;
            field<s32>(newCacheArray, 0x0) = (s32)mCacheAllocator;
            mCachesBegin = (nw::gfx::AnimResult**)v28;
            mCachesEnd = (nw::gfx::AnimResult**)v29;
            mCacheCapacity = v30;
            mCacheAllocator = (nw::os::IAllocator*)v31;
        }
        field<s32>(newCacheArray, 0x8) = field<s32>(newCacheArray, 0x4);
        if (field<s32>(newCacheArray, 0x0) != 0) {
            s32 v32 = field<s32>(newCacheArray, 0x4);
            if (v32 != 0) {
                s32 v33 = field<s32>(newCacheArray, 0x0);
                vcall<void>(v33, 0xC, v32);
            }
        }
        s32 memberNum = (*resAnim)->mMemberNum;
        nw::gfx::AnimResult** cachesBegin = mCachesBegin;
        if (memberNum >= (s32)((u8*)mCachesEnd + -(s32)cachesBegin) >> 2) {
            if ((s32)(mCacheCapacity & 0x3FFFFFFF) < memberNum) {
                if (mCacheAllocator && (s32)(mCacheCapacity >> 0x1E) == 1) {
                    nw::os::IAllocator* cacheAllocator = mCacheAllocator;
                    s32 newCaches = vcall<s32>(cacheAllocator, 0x8, memberNum << 2, 32);
                    nw::gfx::AnimResult** cachesEnd = mCachesEnd;
                    nw::gfx::AnimResult** cachesBegin2 = mCachesBegin;
                    s32 cacheNum = 0;
                    if (cachesBegin2 != cachesEnd) {
                        s32 v39 = newCaches;
                        do {
                            s32 v40 = v39;
                            if (v40 != 0) cachesBegin22 = *cachesBegin2;
                            cachesBegin2 = &cachesBegin2[1];
                            if (v40 != 0) field<s32>(v39, 0x0) = (s32)cachesBegin22;
                            v39 += 4;
                        } while (cachesBegin2 != cachesEnd);
                        cachesBegin2 = mCachesBegin;
                        cacheNum = (s32)((u8*)mCachesEnd + -(s32)cachesBegin2) >> 2;
                    }
                    if (cachesBegin2) {
                        nw::os::IAllocator* cacheAllocator2 = mCacheAllocator;
                        vcall<void>(cacheAllocator2, 0xC, (s32)cachesBegin2);
                    }
                    mCachesBegin = (nw::gfx::AnimResult**)newCaches;
                    mCachesEnd = (nw::gfx::AnimResult**)(newCaches + (cacheNum << 2));
                    mCacheCapacity = mCacheCapacity & (s32)0xC0000000 | memberNum;
                } else {
                    memberNum = mCacheCapacity & 0x3FFFFFFF;
                }
            }
            mCachesEnd = &mCachesBegin[memberNum];
        } else {
            if (memberNum < 0) memberNum = 0;
            mCachesEnd = &cachesBegin[memberNum];
        }
        if (isAllocCache && (*resAnim)->mMemberNum != 0) {
            nw::os::IAllocator* allocator7 = mAllocator;
            s32 cacheSize = calcCacheSize();
            s32 cacheBuffer = vcall<s32>(allocator7, 0x8, cacheSize, 4);
            if (cacheBuffer == 0) result |= (s32)0x80000000;
            mCacheBuffer = (nw::gfx::AnimResult*)cacheBuffer;
            finalResult = result;
            if ((result & (s32)0x80000000) < 0) return finalResult;
            initCaches();
        }
    }
L10E:;
    finalResult = result;
    return finalResult;
}
