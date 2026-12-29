#include "Library/Nerve/WipeBookNrvOut.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeBook.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeBookNrvHide.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void WipeBookNrvOut::execute(al::NerveKeeper* a1)
{
    WipeBook* host = (WipeBook*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::startLayoutAnim(host->mUpperLayout, "Out");
        al::startLayoutAnim(host->mLowerLayout, "Out");
    }
    if (!al::isLayoutAnimEnd(host->mUpperLayout) && !al::isLayoutAnimEnd(host->mLowerLayout)) return;
    al::LayoutActor* upperLayout = host->mUpperLayout;
    upperLayout->kill();
    al::LayoutActor* lowerLayout = host->mLowerLayout;
    lowerLayout->kill();
    al::setNerve((al::LiveActor*)host, &sWipeBookNrvHide);
}
