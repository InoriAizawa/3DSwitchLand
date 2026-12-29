#include "Library/Nerve/SuperStarNrvAppearPopUpForward.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/SuperStar.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperStarNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperStarNrvBound.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void SuperStarNrvAppearPopUpForward::execute(al::NerveKeeper* a1)
{
    al::updateNerveStateAndNextNerve((SuperStar*)a1->mHost, &sSuperStarNrvBound);
}
