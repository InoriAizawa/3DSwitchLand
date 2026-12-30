#include "Library/Nerve/PunpunStateMoveNrvJumpStart.hpp"

#include "Boss/PunpunStateMove.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateMoveNrvJumpStart::execute(al::NerveKeeper* a1)
{
    ((PunpunStateMove*)a1->mHost)->exeJumpStart();
}
