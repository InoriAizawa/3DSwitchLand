#include "Library/Nerve/SuperLeafSpecialNrvOnGround.hpp"

#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Item/SuperStar.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/SuperStarNrvAppearPopUpForward.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"

void SuperStar::appearBySwitch()
{
    sead::Quatf quat;
    sead::Vector3f upDir;
    sead::Vector3f frontDir;
    al::calcUpDir(&upDir, this);
    al::calcFrontDir(&frontDir, this);
    al::makeQuatUpFront(&quat, upDir, frontDir);
    rp::appearItem(this, al::getTrans(this), quat, &sSuperStarNrvAppearPopUpForward);
}

void SuperLeafSpecialNrvOnGround::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((SuperLeafSpecial*)a1->mHost);
}
