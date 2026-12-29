#include "MapObj/WarpLiftWait.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/WarpLift.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerInput.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool rp::isPuppetHoldSquat(PlayerBindPuppet* puppet)
{
    PlayerInput* input = puppet->getInput();
    return input->isHoldSquat();
}

void rp::endBindSquatAndPuppetNull(PlayerBindPuppet** puppet)
{
    PlayerBindPuppet* boundPuppet = *puppet;
    boundPuppet->requestBindEndSquat();
    PlayerBindPuppet* endedPuppet = *puppet;
    endedPuppet->endBind();
    *puppet = NULL;
}

const char* WarpLiftNrvWait::getActionName()
{
    return "Wait";
}

void WarpLiftNrvWait::execute(al::NerveKeeper* nerveKeeper)
{
    sead::Vector3f toPlayer;
    WarpLift* host = (WarpLift*)nerveKeeper->mHost;
    if (host->mPointNum > 1) {
        if (al::isFirstStep(host)) {
            al::invalidateHitSensor(host, "Bind");
            PlayerBindPuppet* puppet = host->mPuppet;
            if (puppet) {
                if (!rp::isPuppetHoldSquat(puppet)) {
                    rp::endBindAndPuppetNull(&host->mPuppet);
                } else {
                    rp::endBindSquatAndPuppetNull(&host->mPuppet);
                }
            }
        }
        if (al::isGreaterEqualStep(host, host->mWaitFrame)) {
            al::validateHitSensor(host, "Bind");
            sead::Vector3f* playerPos = &rp::getPlayerTrans();
            toPlayer.setSub(*playerPos, al::getTrans(host));
            host->mPuppetOffset = toPlayer;
            al::startNerveAction(host, "Move");
        }
    }
}
