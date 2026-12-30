#include "Library/Scene/Scene.hpp"
#include "Library/Thread/FunctorV0FTypes.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::FunctorV0F* al::FunctorV0F::clone()
{
    void* p = operator new(8);
    if (p) {
        field<s32>(p, 0x0) = (s32)data_003D5A2C;
        field<s32>(p, 0x4) = (s32)mFunc;
    }
    return (al::FunctorV0F*)p;
}

void al::FunctorV0F::call()
{
    ((void (*)())mFunc)();
}
