#include "Library/Nerve/DemoEndRollNrvFin.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRoll.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/DemoEndRollNrvFadeOut.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StaffRollLayoutHolderNrvFin.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void StaffRollLayoutHolder::startFin()
{
    al::setNerve(this, &sStaffRollLayoutHolderNrvFin);
}

void DemoEndRollNrvFin::execute(al::NerveKeeper* a1)
{
    DemoEndRoll* host = (DemoEndRoll*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mStaffRoll->startFin();
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 0x9A)) return;
    al::setNerve((al::LiveActor*)host, &sDemoEndRollNrvFadeOut);
}
