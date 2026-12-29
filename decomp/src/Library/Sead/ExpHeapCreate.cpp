#include "Library/Sead/ExpHeap.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::ExpHeap* sead::ExpHeap::create(void* start, u32 size, const sead::SafeString& name, bool isLockEnabled)
{
    void* p2;
    void* createdHeap;
    s32 alignedSize = (s32)size + 3 & ~3;
    if ((u32)alignedSize <= 0xA4) {
        createdHeap = NULL;
    } else {
        if (!start) {
            p2 = NULL;
        } else {
            new (start) sead::ExpHeap(name, NULL, start, alignedSize, 1, isLockEnabled);
            p2 = start;
        }
        ((sead::ExpHeap*)p2)->createMaxSizeFreeMemBlock_();
        createdHeap = p2;
    }
    return (sead::ExpHeap*)createdHeap;
}
