#include "Library/Nerve/HammerBrosStateAttackNrvAfterAttack.hpp"

#include "Enemy/HammerBrosStateAttack.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void HammerBrosStateAttackNrvAfterAttack::execute(al::NerveKeeper* a1)
{
    ((HammerBrosStateAttack*)a1->mHost)->exeWait();
}
