#include "Layout/StaffRollNintendo.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StaffRollNintendoNrvAppear.hpp"
#include "Library/Nerve/StaffRollNintendoNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

void StaffRollNintendo::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sStaffRollNintendoNrvAppear);
}

StaffRollNintendo::StaffRollNintendo(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\130\203\136\203\142\203\164\203\215\201\133\203\213\201\167CopyRight\201\170" /* スタッフロール『CopyRight』 */)
{
    initNerve(&sStaffRollNintendoNrvWait, 0);
    al::initLayoutActor(this, info, "StaffRollNintendo", NULL);
}

void StaffRollNintendoNrvAppear::execute(al::NerveKeeper* a1)
{
    StaffRollNintendo* host = (StaffRollNintendo*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
}
