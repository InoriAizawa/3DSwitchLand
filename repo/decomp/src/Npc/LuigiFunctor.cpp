#include "Npc/LuigiFunctor.hpp"

#include "Library/Thread/FunctorBase.hpp"
#include "Npc/Luigi.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::FunctorBase* LuigiFunctor::clone()
{
    void* functor = operator new(16);
    if (functor) {
        field<s32>(functor, 0x0) = (s32)data_003D5DDC;
        field<s32>(functor, 0x4) = (s32)mObject;
        copy<2>((u8*)functor + 0x8, &mFunction);
    }
    return (al::FunctorBase*)functor;
}

void LuigiFunctor::call()
{
    pcall<void>(mObject, &mFunction);
}
