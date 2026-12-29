#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimpleNrvWaitTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void al::NrvWipeSimple::WipeSimpleNrvWait::execute(al::NerveKeeper* a1)
{
    void* host = a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) al::startLayoutAnim((al::LayoutActor*)host, "Wait");
}
