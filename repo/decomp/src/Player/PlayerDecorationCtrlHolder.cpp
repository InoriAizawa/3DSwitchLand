#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Player/PlayerDecorationCtrlHolder.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void PlayerDecorationCtrlHolder::init()
{
    s32 i = 0;
    for (;;) {
        sead::PtrArrayImpl* ctrls = mCtrls;
        if ((u32)ctrls->mPtrNum <= (u32)i) break;
        void* ptrs = ctrls->mPtrs[i];
        vcall<void>(ptrs, 0x0);
        i++;
    }
}

void PlayerDecorationCtrlHolder::update()
{
    s32 i = 0;
    for (;;) {
        sead::PtrArrayImpl* ctrls = mCtrls;
        if ((u32)ctrls->mPtrNum <= (u32)i) break;
        void* ptrs = ctrls->mPtrs[i];
        vcall<void>(ptrs, 0x4);
        i++;
    }
}

PlayerDecorationCtrlHolder::PlayerDecorationCtrlHolder(s32 maxCtrlNum)
{
    void* ctrls = operator new(0xC);
    if (ctrls) {
        field<s32>(ctrls, 0x0) = 0;
        field<s32>(ctrls, 0x4) = 0;
        field<s32>(ctrls, 0x8) = 0;
    }
    mCtrls = (sead::PtrArrayImpl*)ctrls;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)ctrls, maxCtrlNum, NULL, 4);
}
