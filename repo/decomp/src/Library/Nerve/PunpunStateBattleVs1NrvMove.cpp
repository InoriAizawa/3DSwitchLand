#include "Library/Nerve/PunpunStateBattleVs1NrvMove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleVs1.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateBattleVs1NrvAttack.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateBattleVs1NrvMove::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(PunpunStateBattleVs1*)a1->mHost, &sPunpunStateBattleVs1NrvAttack);
}
