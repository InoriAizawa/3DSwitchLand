#include "Enemy/GororiHolderFree.hpp"

#include "Enemy/Gorori.hpp"
#include "Enemy/GororiHolder.hpp"
#include "Raw.hpp"
#include "Types.hpp"

Gorori* GororiHolder::getFreeGorori()
{
    void** ptrs = mGororis.mPtrs;
    for (;;) {
        if (ptrs == &mGororis.mPtrs[mGororis.mPtrNum]) {
            void* ptrs2 = *mGororis.mPtrs;
            vcall<void>(ptrs2, 0x18);
            return (Gorori*)ptrs2;
        }
        if (field<s8>(*ptrs, 0x54) != 0) break;
        ptrs = &ptrs[1];
    }
    return (Gorori*)*ptrs;
}
