#include "Layout/ButtonBack.hpp"

#include "Demo/DemoPlayerParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonBackNrvAppear.hpp"
#include "Library/Nerve/ButtonBackNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void ButtonBack::appear()
{
    al::LayoutActor::appear();
    mButton->startFromFirst();
    al::startPaneGroupAnim(this, "ButtonBack", "Appear", 0);
    al::setNerve((al::LiveActor*)this, &sButtonBackNrvAppear);
}

ButtonBack::ButtonBack(al::LayoutInitInfo* a1)
    : al::LayoutActor("\226\337\202\351\203\173\203\136\203\223" /* 戻るボタン */)
{
    mButton = NULL;
    mIsEnableB = false;
    mIsDecided = false;
    mIsTouched = false;
    initNerve(&sButtonBackNrvAppear, 0);
    al::initLayoutActor(this, *a1, "ButtonBack", NULL);
    ButtonGroup* buttonGroup = rp::createButtonGroup(a1);
    mButton = buttonGroup;
    rp::addButton(buttonGroup, this, "ButtonBack", "\203\173\203\136\203\223:\226\337\202\351" /* ボタン:戻る */, 0, "ButtonBackButton");
}

void ButtonBack::kill()
{
    mButton->reset();
    al::LayoutActor::kill();
}

void ButtonBackNrvWait::execute(al::NerveKeeper* a1)
{
    ButtonBack* host = (ButtonBack*)a1->mHost;
    rp::updateButtonGroup(host->mButton);
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "ButtonBack", "Wait", 0);
    if (!host->mIsEnableB || !al::isPadTriggerB(0)) {
        if (rp::isButtonDecided(host->mButton, 0)) {
            host->mIsDecided = true;
            host->mIsTouched = true;
        } else if (rp::isButtonReleased(host->mButton, 0)) {
            ButtonBase* buttonBase = rp::getButton(host->mButton, 0);
            buttonBase->release();
            host->mIsTouched = false;
        }
    } else {
        ButtonBase* buttonBase2 = rp::getButton(host->mButton, 0);
        buttonBase2->decide();
        host->mIsDecided = true;
    }
}

void ButtonBackNrvAppear::execute(al::NerveKeeper* a1)
{
    ButtonBack* host = (ButtonBack*)a1->mHost;
    if (!al::isPaneGroupAnimEnd(host, "ButtonBack", 0)) return;
    al::setNerve((al::LiveActor*)host, &sButtonBackNrvWait);
}
