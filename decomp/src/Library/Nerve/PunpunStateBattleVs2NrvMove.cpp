#include "Library/Nerve/PunpunStateBattleVs2NrvMove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleVs2.hpp"
#include "Boss/PunpunStateBattleVs2Parts.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateBattleVs2NrvAttack.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void PunpunStateBattleVs2NrvMove::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(PunpunStateBattleVs2*)a1->mHost, &sPunpunStateBattleVs2NrvAttack);
}
