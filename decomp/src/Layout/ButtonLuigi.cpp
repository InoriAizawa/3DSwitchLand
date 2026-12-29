#include "Layout/ButtonLuigiParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBaseParts.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/ButtonLuigi.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/DualWipe.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/ButtonLuigiNrvAppear.hpp"
#include "Library/Nerve/ButtonLuigiNrvDecide.hpp"
#include "Library/Nerve/ButtonLuigiNrvEnd.hpp"
#include "Library/Nerve/ButtonLuigiNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "MapObj/RestartObj.hpp"
#include "Save/CourseState.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern const char* sButtonLuigiPaneNames[2];

void ButtonLuigi::kill()
{
    mButtonGroup->reset();
    al::LayoutActor::kill();
}

void ButtonLuigi::appear()
{
    s32 v7;
    ButtonGroup* buttonGroup2;
    al::LayoutActor::appear();
    mButtonGroup->startFromFirst();
    s32 buttonId = mButtonId;
    ButtonGroup* buttonGroup = mButtonGroup;
    if (buttonId == -1) {
        rp::invalidateButton(buttonGroup, 0);
        buttonGroup2 = mButtonGroup;
        v7 = 1;
    } else {
        rp::validateButton(buttonGroup, buttonId, false);
        buttonGroup2 = mButtonGroup;
        v7 = mButtonId == 0 ? 1 : 0;
    }
    rp::invalidateButton(buttonGroup2, v7);
    al::startPaneGroupAnim(this, "InOut", "Appear", 0);
    al::setNerve((al::LiveActor*)this, &sButtonLuigiNrvAppear);
}

ButtonLuigi::ButtonLuigi(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\122\201\133\203\130\221\111\221\360:\203\213\203\103\203\127\203\173\203\136\203\223" /* コース選択:ルイジボタン */)
{
    ButtonInitInfo buttonInitInfo;
    s32 v11;
    mButtonId = -1;
    mIsActive = false;
    initNerve(&sButtonLuigiNrvAppear, 0);
    al::initLayoutActor(this, info, "ButtonLuigi", NULL);
    al::createPaneGroup(this, "InOut", 1);
    mButtonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    for (s32 i = 0; i < 2; i++) {
        buttonInitInfo.mIsNoTouch = false;
        buttonInitInfo.mName = NULL;
        buttonInitInfo.mId = -1;
        buttonInitInfo.mPaneName = NULL;
        buttonInitInfo.mIsStartAppear = false;
        buttonInitInfo.mIdSet = NULL;
        buttonInitInfo.mSeName = NULL;
        buttonInitInfo.mSeMax = 0;
        const char* sButtonLuigiPaneNames2 = sButtonLuigiPaneNames[i];
        buttonInitInfo.set(sButtonLuigiPaneNames2, sButtonLuigiPaneNames2, i, "ButtonLuigiButton");
        mButtonGroup->addButton(this, buttonInitInfo);
    }
    if (!rp::isLuigiUnlocked()) {
        v11 = -1;
    } else {
        v11 = rp::isPlayerLuigi() ^ 1;
    }
    mButtonId = v11;
}

void rp::releaseButton(ButtonGroup* group, s32 id)
{
    ButtonBase* buttonBase = rp::getButton(group, id);
    buttonBase->release();
}

bool al::isPadHoldRight(s32 port)
{
    return al::isPadHold(port, 0x80000);
}

void ButtonLuigiNrvDecide::execute(al::NerveKeeper* a1)
{
    ButtonLuigi* host = (ButtonLuigi*)a1->mHost;
    bool v = rp::isButtonReleased(host->mButtonGroup, host->mButtonId);
    if (v) {
        rp::releaseButton(host->mButtonGroup, host->mButtonId);
        host->mButtonId = host->mButtonId == 0 ? 1 : 0;
    }
    rp::updateButtonGroup(host->mButtonGroup);
}

void ButtonLuigiNrvEnd::execute(al::NerveKeeper* a1)
{
    ButtonLuigi* host = (ButtonLuigi*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::startPaneGroupAnim(host, "InOut", "End", 0);
}

void ButtonLuigiNrvWait::execute(al::NerveKeeper* a1)
{
    ButtonLuigi* host = (ButtonLuigi*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    al::isFirstStep(host);
    s32 buttonId = host->mButtonId;
    if ((buttonId != 0 && buttonId != 1) || !rp::isButtonDecided(host->mButtonGroup, buttonId)) return;
    al::setNerve((al::LiveActor*)host, &sButtonLuigiNrvDecide);
}

void ButtonLuigiNrvAppear::execute(al::NerveKeeper* a1)
{
    ButtonLuigi* host = (ButtonLuigi*)a1->mHost;
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    al::setNerve((al::LiveActor*)host, &sButtonLuigiNrvWait);
}
