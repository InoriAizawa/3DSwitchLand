#include "Library/Nn/UnitHeapParts.hpp"

#include "Library/Nn/HeapBase.hpp"
#include "Library/Nn/RomFsArchiveBase.hpp"
#include "Library/Nn/UnitHeap.hpp"
#include "Library/Nn/UnitHeapUnit.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::fnd::UnitHeap::destruct()
{
    field<s32>(this, 0x0) = (s32)data_003D7EBC;
    if (mFreeUnits) mFreeUnits = NULL;
    ((nn::fnd::HeapBase*)this)->~HeapBase();
}

nn::fnd::UnitHeap::UnitHeap(u32 unitSize, u32 start, u32 size, s32 alignment, s32 options)
{
    s32 v4;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    mOptions = 0;
    mFreeUnits = NULL;
    mLock.mLock = 0;
    mLock.mOwner = 0;
    mLock.mLockCount = -1;
    initialize(unitSize, start, size, alignment, options);
    do {
        s32 v3 = ldrex((s32)&mLock);
        v4 = strex(1, (s32)&mLock);
    } while (v4 != 0);
    mLock.mOwner = 0;
    mLock.mLockCount = 0;
}

// Says whether a local static still has to be made; single-threaded here.
bool __cxa_guard_acquire(s32* guard)
{
    s32 isAcquired;
    if (*guard == 0) {
        *guard = 1;
        isAcquired = 1;
    } else {
        isAcquired = 0;
    }
    return isAcquired;
}

void nn::fnd::UnitHeap::initialize(u32 unitSize, u32 start, u32 size, s32 alignment, s32 options)
{
    mOptions = options;
    s32 alignedUnitSize = ((s32)(unitSize + alignment) - 1) / (u32)alignment * alignment;
    mUnitSize = alignedUnitSize;
    s32 alignedStart = ((s32)(start + alignment) - 1) / (u32)alignment * alignment;
    mStart = alignedStart;
    s32 usableSize = (start + size - alignedStart) / (u32)alignedUnitSize * alignedUnitSize;
    s32 nextUnit = 0;
    mSize = usableSize;
    s32 unit_ = usableSize + alignedStart - alignedUnitSize;
    unk2C = (nn::fnd::UnitHeapUnit*)nextUnit;
    mAlignment = alignment;
    if ((u32)alignedStart <= (u32)unit_) {
        do {
            field<s32>(unit_, 0x0) = nextUnit;
            nextUnit = unit_;
            unit_ -= mUnitSize;
        } while (mStart <= (u32)unit_);
    }
    mFreeUnits = (nn::fnd::UnitHeapUnit*)nextUnit;
}
