#include "Layout/WindowIntervalParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/WindowInterval.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WindowIntervalNrvAppear.hpp"
#include "Library/Nerve/WindowIntervalNrvEnd.hpp"
#include "Library/Nerve/WindowIntervalNrvWait.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Save/GameDataFlag.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void WindowInterval::kill()
{
    al::SimpleLayoutAppearWaitEnd* guideAButton = mGuideAButton;
    guideAButton->kill();
    al::WipeSimple* wipeDark = mWipeDark;
    wipeDark->kill();
    al::LayoutActor::kill();
}

void WindowInterval::appear()
{
    al::LayoutActor::appear();
    updateGameDataDate();
    al::SimpleLayoutAppearWaitEnd* guideAButton = mGuideAButton;
    guideAButton->appear();
    mWipeDark->startClose(-1);
    al::setNerve((al::LiveActor*)this, &sWindowIntervalNrvAppear);
}

WindowInterval::WindowInterval(const al::LayoutInitInfo& info)
    : al::LayoutActor("\213\170\214\145\203\105\203\103\203\223\203\150\203\105" /* 休憩ウインドウ */)
{
    mGuideAButton = NULL;
    al::initLayoutActor(this, info, "WindowInterval", NULL);
    mGuideAButton = new al::SimpleLayoutAppearWaitEnd("A\203\173\203\136\203\223\203\113\203\103\203\150" /* Aボタンガイド */, "GuideAButton", info, NULL);
    mWipeDark = new al::WipeSimple("\203\217\203\103\203\166\203\137\201\133\203\116" /* ワイプダーク */, "WipeDark", info, "Interval");
    initNerve(&sWindowIntervalNrvAppear, 0);
}

void WindowIntervalNrvEnd::execute(al::NerveKeeper* a1)
{
    WindowInterval* host = (WindowInterval*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startLayoutAnim(host, "End");
        host->mGuideAButton->end();
        host->mWipeDark->startOpen(-1);
    }
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}

void WindowIntervalNrvWait::execute(al::NerveKeeper* a1)
{
    WindowInterval* host = (WindowInterval*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
    if (!rp::isPadTriggerDecide(0)) return;
    al::setNerve((al::LiveActor*)host, &sWindowIntervalNrvEnd);
}

void WindowIntervalNrvAppear::execute(al::NerveKeeper* a1)
{
    WindowInterval* host = (WindowInterval*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sWindowIntervalNrvWait);
}
