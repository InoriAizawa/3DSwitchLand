#include "Library/Thread/FunctorV0M.hpp"

#include "Library/Thread/FunctorBase.hpp"
#include "Library/Thread/FunctorV0MTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::FunctorBase* al::FunctorV0M::clone()
{
    void* functor = operator new(16);
    if (functor) {
        field<s32>(functor, 0x0) = (s32)data_003D5A3C;
        field<s32>(functor, 0x4) = (s32)mObject;
        copy<2>((u8*)functor + 0x8, &mFunction);
    }
    return (al::FunctorBase*)functor;
}

void al::FunctorV0M::call()
{
    pcall<void>(mObject, &mFunction);
}
