#include "Library/Nerve/PatapataWingWarperNrvStart.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/SceneCameraUtil.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvJump.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Shadow/ShadowVolumeDraw.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Scene/PatapataWingWarper.hpp"
#include "System/Application.hpp"

void PatapataWingWarperNrvStart::execute(al::NerveKeeper* a1)
{
    PatapataWingWarper* host = (PatapataWingWarper*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        rp::startPuppetAction(host->mPuppet, "PatapataWingStart");
        host->mScreenFade->start(0, 0x1E, sColorWhite, 1.0f);
    }
    if (!host->mPuppet->isActionEnd()) return;
    al::setNerve((al::LiveActor*)host, &sPatapataWingWarperNrvJump);
}
