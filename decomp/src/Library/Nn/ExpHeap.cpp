#include "Library/Nn/ExpHeapParts.hpp"

#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/HeapBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::fnd::ExpHeap::finalizeHead()
{
    if (mHead.mSignature != 0) {
        mHead.finalize();
        mHead.mSignature = 0;
    }
}

nn::fnd::ExpHeap::~ExpHeap()
{
    field<s32>(this, 0x0) = (s32)data_003D7E98; // the parent's table
    finalizeHead();
    ((nn::fnd::HeapBase*)this)->~HeapBase();
}
