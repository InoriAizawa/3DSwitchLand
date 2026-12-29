#include "Library/Nerve/al__PropellerCameraNrvAir.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Camera/PropellerCameraExeFly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__PropellerCameraNrvEnd.hpp"
#include "Library/Nerve/al__PropellerCameraNrvFlyStart.hpp"
#include "Library/Nerve/al__PropellerCameraNrvStandBy.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"

void al::PropellerCameraNrvAir::execute(al::NerveKeeper* a1)
{
    al::PropellerCamera* host = (al::PropellerCamera*)a1->mHost;
    if (al::isInAreaObj("InvalidatePropellerCameraArea", rp::getPlayerTrans()) || !*host->mIsEnable) {
        al::setNerve((al::LiveActor*)host, &sPropellerCameraNrvStandBy);
        return;
    }
    if (!rp::isPlayerFlyPropeller()) return;
    al::setNerve((al::LiveActor*)host, &sPropellerCameraNrvFlyStart);
}
