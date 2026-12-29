#include "Layout/TitleMenuParts.hpp"

#include "Input/PadHoldLeft.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBaseParts.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/ButtonTouchParts.hpp"
#include "Layout/CameraMenu.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/TitleMenu.hpp"
#include "Layout/TitleMenuDecide.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleMenuNrvAppearStart.hpp"
#include "Library/Nerve/TitleMenuNrvDecide.hpp"
#include "Library/Nerve/TitleMenuNrvDecideEnd.hpp"
#include "Library/Nerve/TitleMenuNrvStart.hpp"
#include "Library/Nerve/TitleMenuNrvWait.hpp"
#include "Library/Nerve/TitleMenuNrvWaitLoad.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerMgr.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

extern const char* data_003F1A4C;
extern const char* data_003F1A50;

void TitleMenuNrvWait::execute(al::NerveKeeper* a1)
{
    TitleMenu* host = (TitleMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtons);
    if (al::isFirstStep(host)) host->mPushedFlags = 0;
    host->updateInput();
}

bool TitleMenu::updateInput()
{
    const char* jumpPane;
    const char* jumpAnim;
    s32 v8;
    const char* dashPane;
    const char* dashAnim;
    s32 v13;
    const char* crouchPane;
    const char* crouchAnim;
    s32 v18;
    const char* slidePadPane;
    const char* slidePadAnim;
    s32 v23;
    for (s32 i = 0; i < 2; i++) {
        bool isDecided = rp::isButtonDecided(mButtons, i);
        if (isDecided) {
            mDecidedId = i;
            al::setNerve((al::LiveActor*)this, &sTitleMenuNrvDecide);
            return true;
        }
    }
    bool isActive = mIsActive;
    if (unk2D == 1) {
        if (isActive) {
            sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
            s32 ptrNum = sControllerMgr2->mControllers.mPtrNum;
            sead::Controller* controller = sControllerMgr2->mControllers.at(0);
            if ((s32)(controller->mBase.mPadTrig & 1) == 0) {
                sead::Controller* controller2 = ptrNum != 0 ? *sControllerMgr2->mControllers.ptrs() : NULL;
                if ((s32)(controller2->mBase.mPadTrig & 0x800) == 0) {
                    sead::Controller* controller3 = ptrNum != 0 ? *sControllerMgr2->mControllers.ptrs() : NULL;
                    if ((s32)(controller3->mBase.mPadTrig & 0x1000) == 0) {
                        s32 v3 = (ptrNum != 0 ? *sControllerMgr2->mControllers.ptrs() : NULL)->mBase.mPadTrig & 0x8000;
                        if ((s32)((u32)v3 >> 0xF) == 0 || rp::isButtonPushed(mButtons, 0)) return false;
                    }
                }
            }
            al::setNerve((al::LiveActor*)this, &sTitleMenuNrvStart);
            return true;
        }
    } else {
        if (isActive) {
            sead::ControllerMgr* sControllerMgr3 = sControllerMgr;
            s32 ptrNum2 = sControllerMgr3->mControllers.mPtrNum;
            sead::Controller* controller4 = sControllerMgr3->mControllers.at(0);
            if ((s32)(controller4->mBase.mPadTrig & 0x800) == 0) {
                sead::Controller* controller5 = ptrNum2 != 0 ? *sControllerMgr3->mControllers.ptrs() : NULL;
                if ((s32)(controller5->mBase.mPadTrig & 0x1000) == 0) goto L60;
            }
            rp::decideButton(mButtons, 1);
            mDecidedId = 1;
            al::setNerve((al::LiveActor*)this, &sTitleMenuNrvDecide);
            return true;
        }
    L60:;
        bool v6 = al::isPadHoldA(0);
        if (!v6 && !al::isPadHoldB(0)) {
            s32 pushedFlags = mPushedFlags;
            jumpPane = "JumpButton";
            if ((pushedFlags & 1) == 0) goto L79;
            mPushedFlags = pushedFlags & ~1;
            jumpAnim = "Wait";
            v8 = 0;
        } else {
            s32 pushedFlags2 = mPushedFlags;
            jumpPane = "JumpButton";
            if ((pushedFlags2 & 1) != 0) goto L79;
            mPushedFlags = pushedFlags2 | 1;
            jumpAnim = "PushColor";
            v8 = 0;
        }
        al::startPaneGroupAnim(this, jumpPane, jumpAnim, v8);
    L79:;
        bool v11 = al::isPadHoldX(0);
        if (!v11 && !al::isPadHoldY(0)) {
            s32 pushedFlags3 = mPushedFlags;
            dashPane = "DashButton";
            if ((pushedFlags3 & 2) == 0) goto L99;
            mPushedFlags = pushedFlags3 & ~2;
            dashAnim = "Wait";
            v13 = 0;
        } else {
            s32 pushedFlags4 = mPushedFlags;
            dashPane = "DashButton";
            if ((pushedFlags4 & 2) != 0) goto L99;
            mPushedFlags = pushedFlags4 | 2;
            dashAnim = "PushColor";
            v13 = 0;
        }
        al::startPaneGroupAnim(this, dashPane, dashAnim, v13);
    L99:;
        bool v16 = al::isPadHoldL(0);
        if (!v16 && !al::isPadHoldR(0)) {
            s32 pushedFlags5 = mPushedFlags;
            crouchPane = "CrouchButton";
            if ((pushedFlags5 & 8) == 0) goto LB9;
            mPushedFlags = pushedFlags5 & ~8;
            crouchAnim = "Wait";
            v18 = 0;
        } else {
            s32 pushedFlags6 = mPushedFlags;
            crouchPane = "CrouchButton";
            if ((pushedFlags6 & 8) != 0) goto LB9;
            mPushedFlags = pushedFlags6 | 8;
            crouchAnim = "PushColor";
            v18 = 0;
        }
        al::startPaneGroupAnim(this, crouchPane, crouchAnim, v18);
    LB9:;
        bool v21 = al::isPadHoldLeftStickUp(0);
        if (!v21 && !al::isPadHoldLeftStickDown(0) && !al::isPadHoldLeftStickLeft(0) && !al::isPadHoldLeftStickRight(0)) {
            s32 pushedFlags7 = mPushedFlags;
            slidePadPane = "SlidePad";
            if ((pushedFlags7 & 4) == 0) return false;
            mPushedFlags = pushedFlags7 & ~4;
            slidePadAnim = "Wait";
            v23 = 0;
        } else {
            s32 pushedFlags8 = mPushedFlags;
            slidePadPane = "SlidePad";
            if ((pushedFlags8 & 4) != 0) return false;
            mPushedFlags = pushedFlags8 | 4;
            slidePadAnim = "PushColor";
            v23 = 0;
        }
        al::startPaneGroupAnim(this, slidePadPane, slidePadAnim, v23);
    }
    return false;
}

void TitleMenu::kill()
{
    mButtons->reset();
    al::LayoutActor::kill();
    mIsAppeared = false;
}

void TitleMenu::appear()
{
    al::LayoutActor::appear();
    mButtons->startFromFirst();
    s32 v5 = (s8)unk2D;
    if (v5 == 0) {
        al::hidePane(this, "PicBG");
        rp::invalidateButton(mButtons, 0);
        rp::validateButton(mButtons, 1, false);
        al::hidePane(this, "TxtHomeButton");
        al::hidePane(this, "TxtStartA");
        al::startPaneGroupAnim(this, "ButtonStart", "Hide", 0);
    } else if (v5 == 1) {
        rp::invalidateButton(mButtons, 1);
    }
    al::startPaneGroupAnim(this, "InOut", "Appear", 0);
    al::startPaneGroupAnim(this, "ButtonStart", "Hide", 0);
    al::setNerve((al::LiveActor*)this, &sTitleMenuNrvWaitLoad);
    mIsAppeared = true;
}

bool TitleMenu::isAppeared()
{
    return !mIsAlive || !mIsAppeared ? 0 : 1;
}

TitleMenu::TitleMenu(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\136\203\103\203\147\203\213:\211\272\211\346\226\312" /* タイトル:下画面 */)
{
    ButtonInitInfo buttonInitInfo;
    unk2D = -1;
    mPushedFlags = 0;
    mDecidedId = -1;
    mIsAppeared = false;
    mIsActive = true;
    unk3E = 1;
    mIsLoadEnd = false;
    mIsDecidedWhileLoading = false;
    initNerve(&sTitleMenuNrvWait, 0);
    al::initLayoutActor(this, info, "TitleStart", NULL);
    al::createPaneGroup(this, "InOut", 1);
    al::createPaneGroup(this, "ButtonStart", 1);
    al::createPaneGroup(this, "JumpButton", 1);
    al::createPaneGroup(this, "DashButton", 1);
    al::createPaneGroup(this, "CrouchButton", 1);
    al::createPaneGroup(this, "SlidePad", 1);
    mButtons = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    for (s32 i = 0; i < 2; i++) {
        buttonInitInfo.mName = NULL;
        buttonInitInfo.mId = -1;
        buttonInitInfo.mPaneName = NULL;
        buttonInitInfo.mIsNoTouch = false;
        buttonInitInfo.mIdSet = NULL;
        buttonInitInfo.mIsStartAppear = false;
        buttonInitInfo.mSeName = NULL;
        buttonInitInfo.mSeMax = 0;
        if (i == 0) {
            const char* p = data_003F1A4C;
            buttonInitInfo.set(p, p, i, "StreetPassConfigButton");
        } else if (i == 1) {
            const char* p2 = data_003F1A50;
            buttonInitInfo.set(p2, p2, i, "TitleStartBackButton");
        } else {
            s32 v19 = ((s32*)&data_003F1A4C)[i];
            buttonInitInfo.mPaneName = (const char*)v19;
            buttonInitInfo.mName = (const char*)v19;
            buttonInitInfo.mId = i;
        }
        mButtons->addButton(this, buttonInitInfo);
    }
}

bool al::isPadHoldLeftStickUp(s32 port)
{
    return al::isPadHold(port, 0x100000);
}

bool al::isPadHoldLeftStickDown(s32 port)
{
    return al::isPadHold(port, 0x200000);
}

void TitleMenuNrvDecide::execute(al::NerveKeeper* a1)
{
    TitleMenu* host = (TitleMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtons);
    if (al::isFirstStep(host) && al::isNerve((al::LiveActor*)host, &sTitleMenuNrvDecideEnd)) {
        if (!host->mIsDecidedWhileLoading) {
            al::setNerve((al::LiveActor*)host, &sTitleMenuNrvWait);
        } else {
            al::setNerve((al::LiveActor*)host, &sTitleMenuNrvWaitLoad);
            host->mIsDecidedWhileLoading = false;
        }
    }
    if (!rp::isButtonReleased(host->mButtons, host->mDecidedId)) return;
    host->mButtons->resetButtons();
    al::setNerve((al::LiveActor*)host, &sTitleMenuNrvDecideEnd);
}

void TitleMenuNrvWaitLoad::execute(al::NerveKeeper* a1)
{
    TitleMenu* host = (TitleMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtons);
    if (rp::isButtonDecided(host->mButtons, 0)) {
        host->mDecidedId = 0;
        host->mIsDecidedWhileLoading = true;
        al::setNerve((al::LiveActor*)host, &sTitleMenuNrvDecide);
        return;
    }
    if (!host->mIsLoadEnd) return;
    if (host->unk2D == 1) {
        al::setNerve((al::LiveActor*)host, &sTitleMenuNrvAppearStart);
        return;
    }
    al::setNerve((al::LiveActor*)host, &sTitleMenuNrvWait);
}

void TitleMenuNrvAppearStart::execute(al::NerveKeeper* a1)
{
    TitleMenu* host = (TitleMenu*)a1->mHost;
    if (al::isFirstStep(host)) al::startPaneGroupAnim(host, "ButtonStart", "Appear", 0);
    if (host->updateInput() || !al::isPaneGroupAnimEnd(host, "ButtonStart", 0)) return;
    al::startPaneGroupAnim(host, "ButtonStart", "Wait", 0);
    al::setNerve((al::LiveActor*)host, &sTitleMenuNrvWait);
}

void TitleMenuNrvDecideEnd::execute(al::NerveKeeper* a1)
{
    TitleMenu* host = (TitleMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtons);
    if (al::isFirstStep(host) && al::isNerve((al::LiveActor*)host, &sTitleMenuNrvDecideEnd)) {
        if (!host->mIsDecidedWhileLoading) {
            al::setNerve((al::LiveActor*)host, &sTitleMenuNrvWait);
        } else {
            al::setNerve((al::LiveActor*)host, &sTitleMenuNrvWaitLoad);
            host->mIsDecidedWhileLoading = false;
        }
    }
    if (!rp::isButtonReleased(host->mButtons, host->mDecidedId)) return;
    host->mButtons->resetButtons();
    al::setNerve((al::LiveActor*)host, &sTitleMenuNrvDecideEnd);
}
