#include "Library/Nerve/GoAndReturnPartsNrvReturn.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/GoAndReturnParts.hpp"

void GoAndReturnPartsNrvReturn::execute(al::NerveKeeper* a1)
{
    ((GoAndReturnParts*)a1->mHost)->exeReturn();
}

const char* GoAndReturnPartsNrvReturn::getActionName()
{
    return "Return";
}
