#include "Layout/ButtonHoldParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonHold.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonHoldNrvDisable.hpp"
#include "Library/Nerve/ButtonHoldNrvPush.hpp"
#include "Library/Nerve/ButtonHoldNrvPushByCode.hpp"
#include "Library/Nerve/ButtonHoldNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeActionTryStart.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"

void ButtonHold::disable()
{
    ButtonPaneAnim* anim = mAnim;
    anim->start("Disable", 0);
    al::setNerve((al::LiveActor*)this, &sButtonHoldNrvDisable);
}

void ButtonHold::push()
{
    al::setNerve((al::LiveActor*)this, &sButtonHoldNrvPushByCode);
}

void ButtonHold::release()
{
    al::setNerve((al::LiveActor*)this, &sButtonHoldNrvWait);
}

void ButtonHoldNrvPush::execute(al::NerveKeeper* a1)
{
    ((ButtonHold*)a1->mHost)->exePush();
}

void ButtonHold::exePush()
{
    if (al::isFirstStep((al::IUseNerve*)this)) {
        ButtonPaneAnim* anim = mAnim;
        anim->start("PushColor", 1);
        ButtonPaneAnim* anim2 = mAnim;
        anim2->start("Push", 0);
        al::tryStartSeByAction(&((al::IUseAudioKeeper&)*this), "ButtonOn");
    }
    if (al::isNerve((al::LiveActor*)this, &sButtonHoldNrvPush)) {
        ButtonTouch* touch = mTouch;
        if (!touch->isHoldInPane()) {
            al::tryStartSeByAction(&((al::IUseAudioKeeper&)*this), "ButtonOff");
            al::setNerve((al::LiveActor*)this, &sButtonHoldNrvWait);
        }
    }
}

void ButtonHold::enable()
{
    al::setNerve((al::LiveActor*)this, &sButtonHoldNrvWait);
}

ButtonHold::ButtonHold(ButtonTouch* touch, ButtonPaneAnim* anim, const char* name)
    : ButtonBase(touch, anim, name)
{
    initNerve(&sButtonHoldNrvWait, 0);
}

void ButtonHoldNrvWait::execute(al::NerveKeeper* a1)
{
    ButtonHold* host = (ButtonHold*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        ButtonPaneAnim* anim = host->mAnim;
        anim->start(host->mWaitAnimName, 0);
    }
    ButtonTouch* touch = host->mTouch;
    if (!touch->isTriggerInPane()) return;
    al::setNerve((al::LiveActor*)host, &sButtonHoldNrvPush);
}

void ButtonHoldNrvDisable::execute(al::NerveKeeper* a1)
{

}

void ButtonHoldNrvPushByCode::execute(al::NerveKeeper* a1)
{
    ((ButtonHold*)a1->mHost)->exePush();
}
