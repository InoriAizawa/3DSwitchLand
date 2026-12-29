// Memory: heaps, and the operators new that take from them.
#pragma once

#include "Types.hpp"

namespace sead {

class Heap
{
public:
    // The heap that new takes from now.
    static Heap* getCurrent();
};

// Which heap ends an object when none is given.
enum HeapNullOption
{
    HeapNullOption_AlwaysUseSpecifiedHeap = 0,
    HeapNullOption_FindContainHeap = 1,         // the one that the object lies in
    HeapNullOption_DoNotAppendDisposer = 2,     // none
    HeapNullOption_UseCurrentHeap = 3
};

// What a heap ends when it is destroyed.
class IDisposer
{
public:
    IDisposer();
    IDisposer(Heap* heap, HeapNullOption option);
    virtual ~IDisposer();

    Heap* mHeap;        // 4
    IDisposer* mPrev;   // 8
    IDisposer* mNext;   // C
};

} // namespace sead

void* operator new(size_t size);
void operator delete(void* memory);
void* operator new[](size_t size);
void* operator new[](size_t size, sead::Heap* heap, s32 alignment);
