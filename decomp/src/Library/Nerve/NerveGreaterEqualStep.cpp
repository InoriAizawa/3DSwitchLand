#include "Library/Nerve/NerveGreaterEqualStep.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

bool al::isGreaterEqualStep(al::IUseNerve* user, s32 step)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep >= step ? 1 : 0;
}
