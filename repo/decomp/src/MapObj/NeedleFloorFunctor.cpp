#include "MapObj/NeedleFloorFunctor.hpp"

#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/NeedleFloor.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::FunctorBase* NeedleFloorFunctor::clone()
{
    void* functor = operator new(16);
    if (functor) {
        field<s32>(functor, 0x0) = (s32)data_003D5B1C;
        field<s32>(functor, 0x4) = (s32)mObject;
        copy<2>((u8*)functor + 0x8, &mFunction);
    }
    return (al::FunctorBase*)functor;
}

void NeedleFloorFunctor::call()
{
    pcall<void>(mObject, &mFunction);
}
