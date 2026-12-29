#include "Library/Nerve/PunpunStateShellAttackNrvFall.hpp"

#include "Boss/PunpunStateShellAttack.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateShellAttackNrvFall::execute(al::NerveKeeper* a1)
{
    ((PunpunStateShellAttack*)a1->mHost)->exeFall();
}
