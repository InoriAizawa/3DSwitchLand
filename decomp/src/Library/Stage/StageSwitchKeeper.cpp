#include "Library/Area/AreaObj.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

al::StageSwitchKeeper::StageSwitchKeeper()
{
    mAccessers = NULL;
    mAccesserNum = 0;
    mAccesserNum = 5;
    void* p = operator new[](0x28);
    if (p) constructArray(p, (void*)&construct<al::StageSwitchAccesser>, 8, 5);
    mAccessers = (al::StageSwitchAccesser*)p;
}
