#include "Library/Nerve/KeyMoveAndFallPartsNrvMove.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"

void KeyMoveAndFallPartsNrvMove::execute(al::NerveKeeper* a1)
{
    ((KeyMoveAndFallParts*)a1->mHost)->exeMove();
}

const char* KeyMoveAndFallPartsNrvMove::getActionName()
{
    return "Move";
}
