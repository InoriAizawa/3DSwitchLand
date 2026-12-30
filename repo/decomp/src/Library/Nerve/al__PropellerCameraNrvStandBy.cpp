#include "Library/Nerve/al__PropellerCameraNrvStandBy.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/Camera/PropellerCameraExeFly.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__PropellerCameraNrvAir.hpp"
#include "Library/Nerve/al__PropellerCameraNrvEnd.hpp"
#include "Library/Nerve/al__PropellerCameraNrvWait.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Util/PlayerConditionUtil.hpp"

void al::PropellerCameraNrvStandBy::execute(al::NerveKeeper* a1)
{
    al::PropellerCamera* host = (al::PropellerCamera*)a1->mHost;
    if (!rp::isPlayerWearPropeller()) {
        al::setNerve((al::LiveActor*)host, &sPropellerCameraNrvWait);
        return;
    }
    if (al::isInAreaObj("InvalidatePropellerCameraArea", rp::getPlayerTrans()) || !*host->mIsEnable || rp::isPlayerOnGround()) return;
    al::setNerve((al::LiveActor*)host, &sPropellerCameraNrvAir);
}
