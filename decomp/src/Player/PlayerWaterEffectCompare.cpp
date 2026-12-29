#include "Player/PlayerWaterEffectCompare.hpp"

#include "Effect/EffectObjBreathBubble.hpp"
#include "MapObj/EffectObjWaterColumn.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoFileUtil.hpp"
#include "Types.hpp"

// The dead ones come last, where they are taken out.
s32 rp::compareWaterColumn(EffectObjWaterColumn* a, EffectObjWaterColumn* b)
{
    s32 result;
    if (!a->mFlags.mIsDead) {
        if (b->mFlags.mIsDead) {
            result = -1;
            return result;
        }
    } else if (!b->mFlags.mIsDead) {
        result = 1;
        return result;
    }
    result = (s32)((u8*)a + -(s32)b);
    return result;
}

// The dead ones come last, where they are taken out.
s32 rp::compareBreathBubble(EffectObjBreathBubble* a, EffectObjBreathBubble* b)
{
    s32 result;
    if (!a->mFlags.mIsDead) {
        if (b->mFlags.mIsDead) {
            result = -1;
            return result;
        }
    } else if (!b->mFlags.mIsDead) {
        result = 1;
        return result;
    }
    result = (s32)((u8*)a + -(s32)b);
    return result;
}

void PhotoFileNumberArray::shrink()
{
    u32* begin = mBegin;
    s32 usedSize = (s32)((u8*)mEnd + -(s32)begin);
    s32 growNum = mGrowNum;
    if ((u32)(mCapacity - (usedSize >> 2)) >= (u32)(growNum << 1)) {
        if (usedSize >> 2 != 0 || (u32)growNum < (u32)mMinCapacity) {
            reallocate(usedSize >> 2);
            return;
        }
        if (begin) {
            for (s32 i = 0; (u32)i < (u32)(usedSize >> 2); i++) {
            }
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)begin);
            mEnd = NULL;
            mBegin = NULL;
            mCapacity = 0;
        }
    }
}

void PhotoDirectoryNumberArray::shrink()
{
    s32* begin = mBegin;
    s32 usedSize = (s32)((u8*)mEnd + -(s32)begin);
    s32 growNum = mGrowNum;
    if ((u32)(mCapacity - (usedSize >> 2)) >= (u32)(growNum << 1)) {
        if (usedSize >> 2 != 0 || (u32)growNum < (u32)mMinCapacity) {
            reallocate(usedSize >> 2);
            return;
        }
        if (begin) {
            for (s32 i = 0; (u32)i < (u32)(usedSize >> 2); i++) {
            }
            PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
            nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
            vcall<void>(allocator, 0x4, (s32)begin);
            mEnd = NULL;
            mBegin = NULL;
            mCapacity = 0;
        }
    }
}
