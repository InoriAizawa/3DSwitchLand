#include "Layout/StaffRollFin.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StaffRollFinNrvAppear.hpp"
#include "Library/Nerve/StaffRollFinNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void StaffRollFin::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sStaffRollFinNrvAppear);
}

StaffRollFin::StaffRollFin(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\130\203\136\203\142\203\164\203\215\201\133\203\213\201\167\202\250\202\265\202\334\202\242\201\170" /* スタッフロール『おしまい』 */)
{
    initNerve(&sStaffRollFinNrvWait, 0);
    al::initLayoutActor(this, info, "StaffRollFin", NULL);
}

void StaffRollFinNrvAppear::execute(al::NerveKeeper* a1)
{
    StaffRollFin* host = (StaffRollFin*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
}
