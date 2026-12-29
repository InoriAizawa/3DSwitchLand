#include "Library/Nerve/PatapataWingWarperNrvJump.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeClose.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PatapataWingWarperWarp.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "System/StaticInitializersTaskThread.hpp"

void PatapataWingWarperNrvJump::execute(al::NerveKeeper* a1)
{
    PatapataWingWarper* host = (PatapataWingWarper*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::closeWipe(-1.0f);
        rp::startPuppetAction(host->mPuppet, "PatapataWingJump");
    }
    if (!rp::isWipeClosed()) return;
    al::setNerve((al::LiveActor*)host, &sPatapataWingWarperNrvWarp);
}
