#include "Library/Shadow/ShadowKeeperFind.hpp"

#include "Boss/SphereHitInfo.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/S_00420008.hpp"
#include "MapObj/FireBar.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

al::ShadowMask* al::ShadowKeeper::findShadow(const char* shadowName)
{
    al::ShadowMask** candidate;
    al::ShadowMask** found;
    s32 shadowNum = mShadowNum;
    s32 i = 0;
    if (shadowNum > 0) {
        for (;;) {
            if ((u32)mShadowNum <= (u32)i) {
                candidate = mShadows;
            } else {
                s32 maxShadowNum = mMaxShadowNum;
                s32 index = mFirstIndex + i;
                if (maxShadowNum <= index) index -= maxShadowNum;
                candidate = &mShadows[index];
            }
            if (al::isEqualString((*candidate)->mShadowName, shadowName)) break;
            i++;
            if (i >= shadowNum) return NULL;
        }
        if ((u32)mShadowNum <= (u32)i) {
            found = mShadows;
        } else {
            s32 maxShadowNum2 = mMaxShadowNum;
            s32 foundIndex = mFirstIndex + i;
            if (maxShadowNum2 <= foundIndex) foundIndex -= maxShadowNum2;
            found = &mShadows[foundIndex];
        }
        return *found;
    }
    return NULL;
}

// The constructor as a plain function, for arrays.
void al::constructSphereHitInfo(al::SphereHitInfo* hitInfo)
{
    new (hitInfo) al::SphereHitInfo();
}

al::SphereHitInfo::SphereHitInfo()
{
    mDepth = 0.0f;
    mHitPosition.x = 0.0f;
    mHitPosition.y = 0.0f;
    mHitPosition.z = 0.0f;
    mSpherePosition.x = 0.0f;
    mSpherePosition.y = 0.0f;
    mSpherePosition.z = 0.0f;
    mMovingReaction.x = 0.0f;
    mMovingReaction.y = 0.0f;
    mMovingReaction.z = 0.0f;
    mHitLocation = 0;
}

void nw::snd::internal::unlockDriverCommand(void* lock)
{
    s32 r5;
    s32 v4;
    s32 v5;
    s32 lockState;
    s32 isStoreFailed;
    s32 lockNum = (s32)((u8*)data_00420008 + -0x1);
    data_00420008 = (S_00420008*)lockNum;
    if (lockNum == 0) {
        sDriverCommandLock.mOwner = 0;
        do {
            lockState = ldrex((s32)&sDriverCommandLock);
            isStoreFailed = strex(-lockState, (s32)&sDriverCommandLock);
        } while (isStoreFailed != 0);
        if (-lockState > 1) v4 = svc<0x22, 0x3f>(v5, sAddressArbiter, (s32)&sDriverCommandLock, 0, 1, (s32)lock, r5);
    }
}

void nw::snd::internal::lockDriverCommand(void* lock)
{
    if (tls() != sDriverCommandLock.mOwner) {
        for (;;) {
            s32 lockState = ldrex((s32)&sDriverCommandLock);
            if (lockState <= 0) break;
            s32 isStoreFailed = strex(-lockState, (s32)&sDriverCommandLock);
            if (isStoreFailed == 0) {
                sDriverCommandLock.mOwner = tls();
                goto L10;
            }
        }
        clrex();
        sDriverCommandLock.enterImplWithoutBarrier();
    }
L10:;
    data_00420008 = (S_00420008*)((u8*)data_00420008 + 0x1);
}

void al::separateScalarAndDirection(f32* scalar, sead::Vector3f* direction, const sead::Vector3f& vec)
{
    f32 x = vec.x;
    f32 y = vec.y;
    f32 z = vec.z;
    *scalar = __builtin_sqrtf(x * x + y * y + z * z);
    f32 vecX = vec.x;
    f32 y2 = vec.y;
    f32 z2 = vec.z;
    if (vecX * vecX + y2 * y2 + z2 * z2 < 1.0000001e-6f) {
        direction->x = 0.0f;
        direction->y = 0.0f;
        direction->z = 0.0f;
        return;
    }
    direction->x = vecX;
    direction->y = vec.y;
    direction->z = vec.z;
    direction->normalize();
}

void nngxValidateState(s32 mask, bool isValid)
{
    s32 dirtyMask;
    nngx::ContextState* context = sContextState;
    glGetError();
    s32 validMask = mask & ~context->mExcludedStateMask;
    if ((context->mInvalidStateMask & (validMask & 0x2000)) != 0) nngx::updateOtherStates();
    if ((validMask & 128) != 0) {
        dirtyMask = 0x1C00;
        if ((context->mDirtyFlags & 0x1C00) != 0) nngx::updateTextureUnits(&dirtyMask);
    }
    if ((validMask & 0x100) != 0) {
        dirtyMask = 1;
        if ((context->mDirtyFlags & 1) != 0) nngx::updateFrameBuffer();
    }
    if ((validMask & 0x200) != 0 && (context->mDirtyFlags & sDirtyFlags->mVertexFlags) != 0) nngx::updateVertexSources();
    if ((0x1E7F & validMask) != 0) {
        context->unk18 = 1;
        if (!isValid) context->unk19 = 1;
        nngx::updateState(context, validMask);
        context->unk18 = 0;
        context->unk19 = 0;
    }
    if ((validMask & 1) != 0) context->mDirtyFlags &= ~0x100000;
    if ((validMask & 4) != 0) context->mDirtyFlags &= ~0x1800000;
    if ((validMask & 8) != 0) context->mDirtyFlags &= ~0x600000;
    if ((validMask & 16) != 0) context->mDirtyFlags &= ~0x10000;
    if ((validMask & 32) != 0) context->mDirtyFlags &= ~0x80000;
    if ((validMask & 64) != 0) context->mDirtyFlags &= ~0x2004038;
    if ((validMask & 128) != 0) context->mDirtyFlags &= ~0x1C00;
    if ((validMask & 0x100) != 0) context->mDirtyFlags &= ~1;
    if ((validMask & 0x200) != 0) context->mDirtyFlags &= ~0x80C2;
    if ((validMask & 0x400) != 0) context->mDirtyFlags &= ~4;
    if ((validMask & 0x800) != 0) context->mDirtyFlags &= ~0x100;
    if ((validMask & 0x1000) != 0) context->mDirtyFlags &= ~0x200;
    context->mInvalidStateMask &= ~validMask;
    glGetError();
}
