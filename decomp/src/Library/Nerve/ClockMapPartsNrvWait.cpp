#include "Library/Nerve/ClockMapPartsNrvWait.hpp"

#include "Item/Coin.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemGathering.hpp"
#include "Item/LifeTimer.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CoinNrvAppear.hpp"
#include "Library/Nerve/CoinNrvGot.hpp"
#include "Library/Nerve/CoinNrvTimeUp.hpp"
#include "Library/Nerve/CoinNrvWait.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/ClockMapParts.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Sound/TimerSe.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void Coin::appearSwitchOn()
{
    if (al::isNerve(this, &sCoinNrvGot) || al::isNerve(this, &sCoinNrvTimeUp)) return;
    al::LiveActor::appear();
    if (!mLifeTimer) {
        al::setNerve(this, &sCoinNrvWait);
        return;
    }
    al::startHitReaction(this, "\203\130\203\103\203\142\203\140\217\157\214\273" /* スイッチ出現 */);
    al::setNerve(this, &sCoinNrvAppear);
}

void CoinNrvWait::execute(al::NerveKeeper* a1)
{
    Coin* host = (Coin*)a1->mHost;
    if (!host->mIsNoCollider) al::addVelocityToGravity(host, 0.5f);
    if (!host->mIsInWater) {
        rp::setQuatCoinRotateY(host, host->mInitialQuat, 0.0f);
    } else {
        rp::updateCoinRotateInWater(host, host->mInitialQuat, 0.0f);
    }
    if (host->mMtxConnector) {
        al::setTrans(host, host->mInitialTrans);
        al::connectPoseQT(host, host->mMtxConnector);
    }
    LifeTimer* timer = host->mLifeTimer;
    if (timer) {
        rp::holdTimerSe(timer->mTime <= 0x5A ? 1 : 0);
        LifeTimer* currentTimer = host->mLifeTimer;
        currentTimer->update();
        if (host->mLifeTimer->mIsEnd) {
            rp::startTimeUpSe();
            al::setNerve(host, &sCoinNrvTimeUp);
            ItemGathering* gathering = host->mGathering;
            if (gathering) gathering->checkFail();
            host->kill();
        }
    }
}

void CoinNrvAppear::execute(al::NerveKeeper* a1)
{
    Coin* host = (Coin*)a1->mHost;
    f32 rotateDegree = al::calcNerveEaseValue(host, 0x21, -450.0f, 0.0f);
    if (!host->mIsInWater) {
        rp::setQuatCoinRotateY(host, host->mInitialQuat, rotateDegree);
    } else {
        rp::updateCoinRotateInWater(host, host->mInitialQuat, rotateDegree);
    }
    if (!al::isGreaterEqualStep(host, 0x21)) return;
    al::setNerve(host, &sCoinNrvWait);
}

const char* ClockMapPartsNrvWait::getName()
{
    return "Wait";
}

void ClockMapPartsNrvWait::execute(al::NerveKeeper* a1)
{
    ClockMapParts* host = (ClockMapParts*)a1->mHost;
    if (!al::isGreaterEqualStep(host, host->mWaitTime)) return;
    al::startNerveAction(host, "RotateSign");
}
