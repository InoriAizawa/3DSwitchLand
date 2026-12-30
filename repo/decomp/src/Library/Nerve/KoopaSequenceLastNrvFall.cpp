#include "Library/Nerve/KoopaSequenceLastNrvFall.hpp"

#include "Boss/KoopaBattleVibration.hpp"
#include "Boss/KoopaSequenceLast.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/KoopaSequenceLastNrvDecide.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void KoopaSequenceLastNrvFall::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((al::IUseNerve*)(KoopaSequenceLast*)a1->mHost, &sKoopaSequenceLastNrvDecide);
}
