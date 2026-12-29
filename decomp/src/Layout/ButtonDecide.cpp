#include "Layout/ButtonDecide.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonDecideNrvDecide.hpp"
#include "Library/Nerve/ButtonDecideNrvDecideEnd.hpp"
#include "Library/Nerve/ButtonDecideNrvDisable.hpp"
#include "Library/Nerve/ButtonDecideNrvPush.hpp"
#include "Library/Nerve/ButtonDecideNrvPushOut.hpp"
#include "Library/Nerve/ButtonDecideNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeActionTryStart.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"

void ButtonDecide::disable()
{
    ButtonPaneAnim* anim = mAnim;
    anim->start("Disable", 0);
    al::setNerve((al::LiveActor*)this, &sButtonDecideNrvDisable);
}

void ButtonDecide::decide()
{
    if (isDisabled()) return;
    al::setNerve((al::LiveActor*)this, &sButtonDecideNrvDecide);
}

void ButtonDecide::release()
{
    al::setNerve((al::LiveActor*)this, &sButtonDecideNrvWait);
}

void ButtonDecide::start()
{

}

void ButtonDecide::enable()
{
    al::setNerve((al::LiveActor*)this, &sButtonDecideNrvWait);
}

ButtonDecide::ButtonDecide(ButtonTouch* touch, ButtonPaneAnim* anim, const char* name)
    : ButtonBase(touch, anim, name)
{
    initNerve(&sButtonDecideNrvWait, 0);
}

bool ButtonDecide::isDisabled()
{
    return al::isNerve((al::LiveActor*)this, &sButtonDecideNrvDisable);
}

void ButtonDecideNrvWait::execute(al::NerveKeeper* a1)
{
    ButtonDecide* host = (ButtonDecide*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ButtonPaneAnim* anim = host->mAnim;
        anim->start(host->mWaitAnimName, 0);
        ButtonPaneAnim* anim2 = host->mAnim;
        anim2->start(host->mWaitAnimName, 1);
    }
    ButtonTouch* touch = host->mTouch;
    if (!touch->isTriggerInPane()) return;
    al::setNerve((al::LiveActor*)host, &sButtonDecideNrvPush);
}

void ButtonDecideNrvDecide::execute(al::NerveKeeper* a1)
{
    ButtonDecide* host = (ButtonDecide*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ButtonPaneAnim* anim = host->mAnim;
        anim->start("Decide", 0);
        al::tryStartSeByAction(&((al::IUseAudioKeeper&)*host), "ButtonDecided");
    }
    ButtonPaneAnim* anim2 = host->mAnim;
    if (!anim2->isEnd()) return;
    al::setNerve((al::LiveActor*)host, &sButtonDecideNrvDecideEnd);
}

void ButtonDecideNrvPush::execute(al::NerveKeeper* a1)
{
    ButtonDecide* host = (ButtonDecide*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ButtonPaneAnim* anim = host->mAnim;
        anim->start("PushColor", 1);
        ButtonPaneAnim* anim2 = host->mAnim;
        anim2->start("Push", 0);
        al::tryStartSeByAction(&((al::IUseAudioKeeper&)*host), "ButtonOn");
    }
    ButtonTouch* touch = host->mTouch;
    if (touch->isRelease()) {
        al::setNerve((al::LiveActor*)host, &sButtonDecideNrvDecide);
        return;
    }
    ButtonTouch* touch2 = host->mTouch;
    if (touch2->isHoldInPane()) return;
    al::setNerve((al::LiveActor*)host, &sButtonDecideNrvPushOut);
}

void ButtonDecideNrvDecideEnd::execute(al::NerveKeeper* a1)
{

}

void ButtonDecideNrvDisable::execute(al::NerveKeeper* a1)
{

}

void ButtonDecideNrvPushOut::execute(al::NerveKeeper* a1)
{
    ButtonDecide* host = (ButtonDecide*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ButtonPaneAnim* anim = host->mAnim;
        anim->start(host->mWaitAnimName, 0);
        al::tryStartSeByAction(&((al::IUseAudioKeeper&)*host), "ButtonOff");
    }
    ButtonTouch* touch = host->mTouch;
    if (!touch->isHold()) {
        al::setNerve((al::LiveActor*)host, &sButtonDecideNrvWait);
        return;
    }
    ButtonTouch* touch2 = host->mTouch;
    if (!touch2->isHoldInPane()) return;
    al::setNerve((al::LiveActor*)host, &sButtonDecideNrvPush);
}
