#include "Library/Nerve/NerveFirstStep.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

bool al::isFirstStep(al::IUseNerve* user)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep == 0 ? 1 : 0;
}
