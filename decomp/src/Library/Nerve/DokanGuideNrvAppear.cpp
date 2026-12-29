#include "Library/Nerve/DokanGuideNrvAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/DokanGuide.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DokanGuideNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void DokanGuideNrvAppear::execute(al::NerveKeeper* a1)
{
    DokanGuide* host = (DokanGuide*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sDokanGuideNrvWait);
}
