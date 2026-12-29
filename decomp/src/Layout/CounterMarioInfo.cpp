#include "Layout/CounterMarioInfo.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/BalloonMiiIconParts.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CounterMarioInfoNrvAppear.hpp"
#include "Library/Nerve/CounterMarioInfoNrvEnd.hpp"
#include "Library/Nerve/CounterMarioInfoNrvFlash.hpp"
#include "Library/Nerve/CounterMarioInfoNrvHide.hpp"
#include "Library/Nerve/CounterMarioInfoNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CounterMarioInfo::appear()
{
    al::LayoutActor::appear();
    setPlayerLeftText(this, "TxtMario", rp::getCurrentPlayerLeftNum() + 1, -1);
    al::setNerve((al::LiveActor*)this, &sCounterMarioInfoNrvHide);
}

CounterMarioInfo::CounterMarioInfo(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name)
{
    initNerve(&sCounterMarioInfoNrvHide, 0);
    al::initLayoutActor(this, info, "CounterMarioInfo", NULL);
    al::initLayoutAudioKeeper(this, "CounterMarioInfo", 4);
}

void CounterMarioInfoNrvEnd::execute(al::NerveKeeper* a1)
{
    CounterMarioInfo* host = (CounterMarioInfo*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "End");
    if (!al::isLayoutAnimEnd(host)) return;
    host->kill();
}

void CounterMarioInfoNrvWait::execute(al::NerveKeeper* a1)
{
    CounterMarioInfo* host = (CounterMarioInfo*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Wait");
    if (!al::isGreaterStep(host, 8)) return;
    al::setNerve((al::LiveActor*)host, &sCounterMarioInfoNrvFlash);
}

void CounterMarioInfoNrvAppear::execute(al::NerveKeeper* a1)
{
    CounterMarioInfo* host = (CounterMarioInfo*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
    if (!al::isLayoutAnimEnd(host)) return;
    al::setNerve((al::LiveActor*)host, &sCounterMarioInfoNrvWait);
}

void CounterMarioInfoNrvFlash::execute(al::NerveKeeper* a1)
{
    CounterMarioInfo* host = (CounterMarioInfo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startLayoutAnim(host, "Flash");
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyPlayerDec");
        setPlayerLeftText(host, "TxtMario", rp::getCurrentPlayerLeftNum(), -1);
    }
    if (!al::isGreaterStep(host, 0x14)) return;
    al::setNerve((al::LiveActor*)host, &sCounterMarioInfoNrvEnd);
}

void CounterMarioInfoNrvHide::execute(al::NerveKeeper* a1)
{
    CounterMarioInfo* host = (CounterMarioInfo*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startLayoutAnim(host, "Appear");
        al::startFreezeLayoutAnim(host, "Appear", 0.0f);
    }
    if (!al::isGreaterStep(host, 0)) return;
    al::setNerve((al::LiveActor*)host, &sCounterMarioInfoNrvAppear);
}
