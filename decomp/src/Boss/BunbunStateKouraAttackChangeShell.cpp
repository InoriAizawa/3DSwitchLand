#include "Boss/BunbunStateKouraAttack.hpp"
#include "Boss/BunbunStateKouraAttackParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/BunbunStateKouraAttackNrvChangeShell.hpp"
#include "Library/Nerve/NerveTypes.hpp"

bool BunbunStateKouraAttack::isChangeShell()
{
    return al::isNerve((al::LiveActor*)this, &sBunbunStateKouraAttackNrvChangeShell);
}
