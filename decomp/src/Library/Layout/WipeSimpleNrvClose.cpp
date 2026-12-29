#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/WipeSimpleNrvCloseTypes.hpp"
#include "Library/Layout/WipeSimpleNrvWaitTypes.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void al::NrvWipeSimple::WipeSimpleNrvClose::execute(al::NerveKeeper* a1)
{
    void* host = a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host) || !al::isLayoutAnimEnd((al::LayoutActor*)host)) return;
    al::setNerve((al::LiveActor*)host, &sWipeSimpleNrvWait);
}
