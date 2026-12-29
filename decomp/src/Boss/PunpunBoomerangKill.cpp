#include "Boss/PunpunBoomerangKill.hpp"

#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void rp::killBoomerangs(sead::PtrArrayImpl* boomerangs)
{
    void** ptrs = boomerangs->mPtrs;
    while (ptrs != &boomerangs->mPtrs[boomerangs->mPtrNum]) {
        if (field<s8>(*ptrs, 0x54) == 0) {
            void* ptrs2 = *ptrs;
            vcall<void>(ptrs2, 0x14);
        }
        ptrs = &ptrs[1];
    }
}
