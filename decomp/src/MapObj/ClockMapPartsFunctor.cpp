#include "MapObj/ClockMapPartsFunctor.hpp"

#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/ClockMapParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::FunctorBase* ClockMapPartsFunctor::clone()
{
    void* functor = operator new(16);
    if (functor) {
        field<s32>(functor, 0x0) = (s32)data_003D5B7C;
        field<s32>(functor, 0x4) = (s32)mObject;
        copy<2>((u8*)functor + 0x8, &mFunction);
    }
    return (al::FunctorBase*)functor;
}

void ClockMapPartsFunctor::call()
{
    pcall<void>(mObject, &mFunction);
}
