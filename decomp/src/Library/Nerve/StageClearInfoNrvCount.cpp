#include "Library/Nerve/StageClearInfoNrvCount.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageClearInfoNrvCountEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Save/CoinNum.hpp"
#include "Save/GameDataFileCoin.hpp"
#include "Types.hpp"

bool StageClearInfo::countTime()
{
    if (mTimeLeft <= 0) return true;

    mTimeLeft--;
    setTimeText(mTimeCounter, "TxtTime", mTimeLeft);
    mCoinCountStep++;
    if (mCoinCountStep >= 10) {
        mCoinCountStep = 0;
        if (rp::addCoin_00138B60()) {
            if (mPlayerLeftNum == 1109) {
                al::startSeByName(mCoinCounter, "SeSy1000Up");
            } else if (mPlayerLeftNum == 999) {
                al::startSeByName(mCoinCounter, "SeSy1000Up");
            } else {
                al::startSeByName(mCoinCounter, "SeSy1Up");
            }
            mPlayerLeftNum++;
            mOneUpText->appear();
        }
        setCoinNumText(mCoinCounter, "TxtCoin", rp::getCoinNum());
        if (rp::getCoinNum() & 1) al::startLayoutAnim(mCoinCounter, "ResultFlash");
        al::startSeByName(mCoinCounter, "SeSyCoinCountUpResult");
    }
    if (mTimeLeft > 0) return false;

    al::startSeByName(mTimeCounter, "SeSyTimerCountDownResultEnd");
    return true;
}

void StageClearInfoNrvCount::execute(al::NerveKeeper* a1)
{
    StageClearInfo* host = (StageClearInfo*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        al::startLayoutAnim(host->mCoinCounter, "ResultWait");
        al::startLayoutAnim(host->mTimeCounter, "ResultWait");
    }
    al::IUseAudioKeeper* timeCounter = (al::IUseAudioKeeper*)(void*)host->mTimeCounter;
    if (timeCounter) timeCounter = (al::IUseAudioKeeper*)((u8*)timeCounter + 0x4);
    al::holdSeByName(timeCounter, "SeSyLvTimerCountDownResult", 2);
    for (s32 i = 0; i < 7; i++) {
        if (host->countTime()) {
            al::setNerve((al::LiveActor*)host, &sStageClearInfoNrvCountEnd);
            return;
        }
    }
}
