#include "Library/Nerve/PunpunStateBattleVs4NrvMove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleVs4.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateBattleVs4NrvAttack.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateBattleVs4NrvMove::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(PunpunStateBattleVs4*)a1->mHost, &sPunpunStateBattleVs4NrvAttack);
}
