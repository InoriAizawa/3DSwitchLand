#include "Library/Nerve/GyroLauncherNrvDokanOut.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/Nerve/GyroLauncherNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GyroLauncher.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void GyroLauncherNrvDokanOut::execute(al::NerveKeeper* a1)
{
    GyroLauncher* host = (GyroLauncher*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::showPuppetModel(host->mPlayerPuppet);
        rp::startPuppetAction(host->mPlayerPuppet, sead::SafeString("DokanOut"));
    }
    if (!rp::isPuppetActionEnd(host->mPlayerPuppet)) return;
    al::validateClipping(host);
    rp::movePuppetOnGround(host->mPlayerPuppet);
    rp::endPuppetAndNull(&host->mPlayerPuppet, NULL);
    al::setNerve(host, &sGyroLauncherNrvWait);
}
