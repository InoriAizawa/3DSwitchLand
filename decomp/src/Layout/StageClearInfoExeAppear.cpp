#include "Layout/StageClearInfoExeAppear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageClearInfoNrvCount.hpp"
#include "Save/CoinNum.hpp"
#include "Types.hpp"

void StageClearInfo::exeAppear()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        mWipeCurtain->setClearTime(mClearTime, mIsBestTime);
        mWipeCurtain->appearResult();
        mWipeCurtainLower->startClose(-1);
        al::LayoutActor* coinCounter = mCoinCounter;
        coinCounter->appear();
        s32 coinNum = rp::getCoinNum();
        setCoinNumText(mCoinCounter, "TxtCoin", coinNum);
        al::LayoutActor* timeCounter = mTimeCounter;
        timeCounter->appear();
        setTimeText(mTimeCounter, "TxtTime", mTimeLeft);
        al::startLayoutAnim(mCoinCounter, "Wait");
        al::startLayoutAnim(mTimeCounter, "Wait");
    }
    if (al::isStep((al::IUseNerve*)this, 0xA)) {
        al::startLayoutAnim(mCoinCounter, "ResultAppear");
        al::startLayoutAnim(mTimeCounter, "ResultAppear");
    }
    al::isStep((al::IUseNerve*)this, 0xF);
    if (!mWipeCurtain->isResultWait() || !mWipeCurtainLower->isCloseEnd() || !al::isLayoutAnimEnd(mCoinCounter) || !al::isLayoutAnimEnd(mTimeCounter)) return;
    al::setNerve((al::LiveActor*)this, &sStageClearInfoNrvCount);
}
