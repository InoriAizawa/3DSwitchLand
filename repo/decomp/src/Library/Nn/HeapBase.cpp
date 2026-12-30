#include "Library/Nn/HeapBase.hpp"

#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nn::fnd::HeapBase::~HeapBase()
{
    if (mParent) nn::dbg::breakAsPanic();
    if (mChildren) nn::dbg::breakAsPanic();
    void* nextChild = mChildren;
    if (nextChild) {
        do {
            void* child = nextChild;
            nextChild = (void*)field<s32>(nextChild, 0x4);
            field<s32>(child, 0x4) = 0;
            field<s32>(child, 0x0) = 0;
        } while (nextChild);
        mChildren = NULL;
    }
}
