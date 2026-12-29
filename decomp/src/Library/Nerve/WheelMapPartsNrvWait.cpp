#include "Library/Nerve/WheelMapPartsNrvWait.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/WheelMapParts.hpp"

void WheelMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    ((WheelMapParts*)a1->mHost)->exeWait();
}

const char* WheelMapPartsNrvWait::vf08()
{
    return "Wait";
}
