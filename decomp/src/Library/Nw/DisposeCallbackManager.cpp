#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/S_0042A4D4.hpp"
#include "Library/Nw/SoundArchiveLoaderItem.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Tells all callbacks that the memory is about to go away.
void nw::snd::internal::driver::DisposeCallbackManager::dispose(void* address, u32 size)
{
    S_0042A4D4* node;
    bool isAcquired2;
    s32 isEnd;
    if ((sDisposeCallbackManagerGuard & 1) != 0) {
        node = data_0042A4D4;
        if ((sDisposeCallbackManagerGuard & 1) != 0) goto L2A;
    } else {
        bool isAcquired = __cxa_guard_acquire(&sDisposeCallbackManagerGuard);
        if (!isAcquired) {
            node = data_0042A4D4;
            if ((sDisposeCallbackManagerGuard & 1) != 0) goto L2A;
        } else {
            data_0042A4D4 = (S_0042A4D4*)&data_0042A4D4;
            sDisposeCallbackManager.mCallbackList.mCount = 0;
            data_0042A4D8 = (S_0042A4D4*)&data_0042A4D4;
            node = data_0042A4D4;
            if ((sDisposeCallbackManagerGuard & 1) != 0) goto L2A;
        }
    }
    isAcquired2 = __cxa_guard_acquire(&sDisposeCallbackManagerGuard);
    if (isAcquired2) {
        data_0042A4D4 = (S_0042A4D4*)&data_0042A4D4;
        sDisposeCallbackManager.mCallbackList.mCount = 0;
        data_0042A4D8 = (S_0042A4D4*)&data_0042A4D4;
    }
L2A:;
    s32 isEmpty = (s32)node != (s32)&data_0042A4D4 ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            S_0042A4D4* currentNode = node;
            node = node->unk0;
            vcall<void>(((u8*)currentNode + -0x4), 0x8, (s32)address, (s32)((u8*)address + size));
            S_0042A4D4* nextNode = node;
            if ((sDisposeCallbackManagerGuard & 1) == 0 && __cxa_guard_acquire(&sDisposeCallbackManagerGuard)) {
                data_0042A4D4 = (S_0042A4D4*)&data_0042A4D4;
                sDisposeCallbackManager.mCallbackList.mCount = 0;
                data_0042A4D8 = (S_0042A4D4*)&data_0042A4D4;
            }
            isEnd = (s32)nextNode != (s32)&data_0042A4D4 ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
}

nw::ut::internal::LinkListImpl* nw::ut::internal::LinkListImpl::destruct()
{
    eraseRange(mNode.mNext, &mNode);
    return this;
}
