#include "MapObj/WaterFlowHolder.hpp"

#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

WaterFlowHolder::WaterFlowHolder()
{
    void* flows = operator new(0xC);
    if (flows) {
        field<s32>(flows, 0x0) = 0;
        field<s32>(flows, 0x4) = 0;
        field<s32>(flows, 0x8) = 0;
    }
    mFlows = (sead::PtrArrayImpl*)flows;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)flows, 32, NULL, 4);
}
