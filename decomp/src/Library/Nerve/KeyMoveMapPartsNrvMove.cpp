#include "Library/Nerve/KeyMoveMapPartsNrvMove.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KeyMoveMapParts.hpp"

void KeyMoveMapPartsNrvMove::execute(al::NerveKeeper* a1)
{
    ((KeyMoveMapParts*)a1->mHost)->exeMove();
}

const char* KeyMoveMapPartsNrvMove::vf08()
{
    return "Move";
}
