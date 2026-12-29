#include "Library/Nerve/al__CameraDashAngleTunerNrvDash.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Camera/CameraDashAngleTuner.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__CameraDashAngleTunerNrvDashEnd.hpp"
#include "Util/PadHoldUtil.hpp"

void al::CameraDashAngleTunerNrvDash::execute(al::NerveKeeper* a1)
{
    al::CameraDashAngleTuner* host = (al::CameraDashAngleTuner*)a1->mHost;
    if (rp::isPadHoldDash(0)) return;
    al::setNerve((al::LiveActor*)host, &sCameraDashAngleTunerNrvDashEnd);
}
