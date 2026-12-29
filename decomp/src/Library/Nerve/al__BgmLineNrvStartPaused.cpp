#include "Library/Nerve/al__BgmLineNrvStartPaused.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineParts.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__BgmLineNrvWait.hpp"
#include "System/Application.hpp"

void al::BgmLineNrvStartPaused::execute(al::NerveKeeper* a1)
{
    al::BgmLine* host = (al::BgmLine*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->start(host->mNextKind);
    host->mPauseCtrl->pause(1, 0);
    al::setNerve((al::LiveActor*)host, &sBgmLineNrvWait);
}
