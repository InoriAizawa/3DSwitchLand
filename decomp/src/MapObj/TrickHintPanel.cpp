#include "MapObj/TrickHintPanel.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/HitReactionStartOnly.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NrvTrickHintPanel__TrickHintPanelNrvOff.hpp"
#include "Library/Nerve/NrvTrickHintPanel__TrickHintPanelNrvOn.hpp"
#include "Library/Nerve/NrvTrickHintPanel__TrickHintPanelNrvWait.hpp"
#include "Library/Nerve/NrvTrickHintPanel__TrickHintPanelNrvnrv3.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/TrickHintPanelTypes.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool TrickHintPanel::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isMsgPlayerFloorTouch(msg)) {
        if (al::isNerve(this, &sTrickHintPanelNrvWait)) {
            al::setNerve(this, &sTrickHintPanelNrvOn);
            return true;
        }
        if (al::isNerve(this, &sTrickHintPanelNrvnrv3)) {
            al::setNerve(this, &sTrickHintPanelNrvnrv3);
            return true;
        }
    }
    return false;
}

void TrickHintPanel::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initNerve(this, &sTrickHintPanelNrvWait, 0);
    mCamera = al::initObjectCameraNoPlacementId(this, "");
    makeActorAppeared();
}

TrickHintPanel::TrickHintPanel(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mCamera = NULL;
    mIsStarted = false;
}

void NrvTrickHintPanel::TrickHintPanelNrvWait::execute(al::NerveKeeper* a1)
{

}

void NrvTrickHintPanel::TrickHintPanelNrvOn::execute(al::NerveKeeper* a1)
{
    TrickHintPanel* host = (TrickHintPanel*)a1->mHost;
    if (!host->mIsStarted) {
        al::startHitReactionStart(host);
        host->mIsStarted = true;
    }
    al::startHitReaction(host, "\203\111\203\223" /* オン */);
    al::startCamera(host->mCamera);
    al::invalidateClipping(host);
    al::setNerve(host, &sTrickHintPanelNrvnrv3);
}

void NrvTrickHintPanel::TrickHintPanelNrvnrv3::execute(al::NerveKeeper* a1)
{
    TrickHintPanel* host = (TrickHintPanel*)a1->mHost;
    if (rp::isPlayerOnGround() && !al::isGreaterStep(host, 0x14)) return;
    al::setNerve(host, &sTrickHintPanelNrvOff);
}

void NrvTrickHintPanel::TrickHintPanelNrvOff::execute(al::NerveKeeper* a1)
{
    TrickHintPanel* host = (TrickHintPanel*)a1->mHost;
    if (!rp::isPlayerOnGround()) return;
    al::endCamera(host->mCamera);
    al::validateClipping(host);
    al::setNerve(host, &sTrickHintPanelNrvWait);
}
