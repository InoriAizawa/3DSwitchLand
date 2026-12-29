#include "Layout/ButtonBack.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Layout/WipeCurtain.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/SimpleLayoutAppear.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageClearInfoNrvHide.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

StageClearInfo::StageClearInfo(const al::LayoutInitInfo& info)
{
    mWipeCurtain = NULL;
    mWipeCurtainLower = NULL;
    mCoinCounter = NULL;
    mTimeCounter = NULL;
    mOneUpText = NULL;
    mTimeLeft = 0;
    mClearTime = 0;
    mCoinCountStep = 0;
    mIsBestTime = false;
    mPlayerLeftNum = 0;
    mWipeCurtain = new WipeCurtain("\203\212\203\125\203\213\203\147\203\112\201\133\203\145\203\223(\217\343\211\346\226\312)" /* リザルトカーテン(上画面) */, info);
    mWipeCurtainLower = new al::WipeSimple("\203\212\203\125\203\213\203\147\203\112\201\133\203\145\203\223(\211\272\211\346\226\312)" /* リザルトカーテン(下画面) */, "WipeCurtainD", info, NULL);
    al::LayoutActor* coinCounter = new al::LayoutActor("\203\122\203\103\203\223\203\112\203\105\203\223\203\136" /* コインカウンタ */);
    mCoinCounter = coinCounter;
    al::initLayoutActor(coinCounter, info, "CounterCoin", "OverCurtain");
    al::LayoutActor* timeCounter = new al::LayoutActor("\203\136\203\103\203\200\203\112\203\105\203\223\203\136" /* タイムカウンタ */);
    mTimeCounter = timeCounter;
    al::initLayoutActor(timeCounter, info, "CounterTimeLimit", NULL);
    mOneUpText = new al::SimpleLayoutAppear("\202\120\202\164\202\157" /* １ＵＰ */, "GameOneUp", info, "OverCurtain");
    initNerve(&sStageClearInfoNrvHide, 0);
}
