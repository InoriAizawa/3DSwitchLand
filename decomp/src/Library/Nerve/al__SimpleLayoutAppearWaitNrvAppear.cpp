#include "Library/Nerve/al__SimpleLayoutAppearWaitNrvAppear.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/SimpleLayoutAppearWait.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__SimpleLayoutAppearWaitNrvWait.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

void al::SimpleLayoutAppearWaitNrvAppear::execute(al::NerveKeeper* a1)
{
    al::SimpleLayoutAppearWait* host = (al::SimpleLayoutAppearWait*)a1->mHost;
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sSimpleLayoutAppearWaitNrvWait);
}
