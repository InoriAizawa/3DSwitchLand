#include "Library/Nerve/al__BgmLineNrvStartAfterStop.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineParts.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__BgmLineNrvWait.hpp"
#include "System/Application.hpp"

void al::BgmLineNrvStartAfterStop::execute(al::NerveKeeper* a1)
{
    al::BgmLine* host = (al::BgmLine*)a1->mHost;
    if (!al::isStep((al::IUseNerve*)host, host->mStopFrames)) return;
    const char* nextKind = host->mNextKind;
    if (!nextKind) {
        host->mIsActive = false;
    } else {
        host->start(nextKind);
    }
    al::setNerve((al::LiveActor*)host, &sBgmLineNrvWait);
}
