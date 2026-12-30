#include "Layout/StaffRollJob.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StaffRollJobNrvAppear.hpp"
#include "Library/Nerve/StaffRollJobNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

void StaffRollJob::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sStaffRollJobNrvAppear);
}

StaffRollJob::StaffRollJob(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\130\203\136\203\142\203\164\203\215\201\133\203\213\201\167\220\105\216\355\201\170" /* スタッフロール『職種』 */)
{
    initNerve(&sStaffRollJobNrvWait, 0);
    al::initLayoutActor(this, info, "StaffRollJob", NULL);
}

void StaffRollJobNrvAppear::execute(al::NerveKeeper* a1)
{

}
