#include "Layout/PauseMenuParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PauseMenu.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PauseMenuNrvAppear.hpp"
#include "Library/Nerve/PauseMenuNrvConfirmCourseSelect.hpp"
#include "Library/Nerve/PauseMenuNrvConfirmTitle.hpp"
#include "Library/Nerve/PauseMenuNrvEnd.hpp"
#include "Library/Nerve/PauseMenuNrvEndCourseSelect.hpp"
#include "Library/Nerve/PauseMenuNrvEndTitle.hpp"
#include "Library/Nerve/PauseMenuNrvSelect.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Raw.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void PauseMenu::kill()
{
    al::LayoutAppearWait* upperLayout = mUpperLayout;
    upperLayout->kill();
    mButtonGroup->kill();
    al::LayoutActor::kill();
}

void PauseMenu::appear()
{
    al::LayoutActor::appear();
    al::LayoutAppearWait* upperLayout = mUpperLayout;
    upperLayout->appear();
    mConfirmWindow = NULL;
    al::setNerve((al::LiveActor*)this, &sPauseMenuNrvAppear);
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyPauseOn");
}

void PauseMenuNrvSelect::execute(al::NerveKeeper* a1)
{
    PauseMenu* host = (PauseMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (!rp::isButtonDecided(host->mButtonGroup, 0)) {
        if (rp::isButtonDecided(host->mButtonGroup, 1)) {
            host->mConfirmWindow = rp::startSystemConfirm("GoBackCourseSelect");
            al::setNerve((al::LiveActor*)host, &sPauseMenuNrvConfirmCourseSelect);
            return;
        }
        if (rp::isButtonDecided(host->mButtonGroup, 2)) {
            host->mConfirmWindow = rp::startSystemConfirm("GoBackTitle");
            al::setNerve((al::LiveActor*)host, &sPauseMenuNrvConfirmTitle);
            return;
        }
        if (al::isPadTriggerB(0) || al::isPadTriggerY(0) || rp::isPadTriggerStartOrSelect(0)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyPauseOff");
            rp::decideButton(host->mButtonGroup, 0);
            al::setNerve((al::LiveActor*)host, &sPauseMenuNrvEnd);
        }
    } else {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyPauseOff");
        al::setNerve((al::LiveActor*)host, &sPauseMenuNrvEnd);
    }
}

void PauseMenuNrvAppear::execute(al::NerveKeeper* a1)
{
    s32 j;
    s32 i;
    PauseMenu* host = (PauseMenu*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "Appear", 0);
        for (i = 0; i < 3; i++) {
            s32 buttonIndex = (u8)i;
            if (buttonIndex == 1) {
                bool isDisableCourseSelect = host->mIsDisableCourseSelect;
                if (!isDisableCourseSelect) {
                    bool isEnableCourseSelect = rp::isPlayerOnGround((al::LiveActor*)isDisableCourseSelect);
                    if (!isEnableCourseSelect) {
                        isEnableCourseSelect = rp::isPlayerBindAction();
                        if (!isEnableCourseSelect) {
                            isEnableCourseSelect = rp::isPlayerSwim((al::LiveActor*)isEnableCourseSelect);
                            if (!isEnableCourseSelect) goto L3C;
                        }
                    }
                    if (rp::isPlayerNotOnDamageFloor((al::LiveActor*)isEnableCourseSelect)) goto L3F;
                }
            } else {
                if (buttonIndex != 2) goto L3F;
                bool isDisableTitle = host->mIsDisableTitle;
                if (!isDisableTitle) {
                    bool isEnableTitle = rp::isPlayerOnGround((al::LiveActor*)isDisableTitle);
                    if (!isEnableTitle) {
                        isEnableTitle = rp::isPlayerBindAction();
                        if (!isEnableTitle) {
                            isEnableTitle = rp::isPlayerSwim((al::LiveActor*)isEnableTitle);
                            if (!isEnableTitle) goto L3C;
                        }
                    }
                    if (rp::isPlayerNotOnDamageFloor((al::LiveActor*)isEnableTitle)) goto L3F;
                }
            }
        L3C:;
            rp::disableButton(host->mButtonGroup, i);
        L3F:;
        }
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->mButtonGroup->startFromFirst();
    for (j = 0; j < 3; j++) {
        s32 buttonIndex2 = (u8)j;
        if (buttonIndex2 == 1) {
            bool isDisableCourseSelect2 = host->mIsDisableCourseSelect;
            if (!isDisableCourseSelect2) {
                bool isEnableCourseSelect2 = rp::isPlayerOnGround((al::LiveActor*)isDisableCourseSelect2);
                if (!isEnableCourseSelect2) {
                    isEnableCourseSelect2 = rp::isPlayerBindAction();
                    if (!isEnableCourseSelect2) {
                        isEnableCourseSelect2 = rp::isPlayerSwim((al::LiveActor*)isEnableCourseSelect2);
                        if (!isEnableCourseSelect2) goto L7B;
                    }
                }
                if (rp::isPlayerNotOnDamageFloor((al::LiveActor*)isEnableCourseSelect2)) goto L7E;
            }
        } else {
            if (buttonIndex2 != 2) goto L7E;
            bool isDisableTitle2 = host->mIsDisableTitle;
            if (!isDisableTitle2) {
                bool isEnableTitle2 = rp::isPlayerOnGround((al::LiveActor*)isDisableTitle2);
                if (!isEnableTitle2) {
                    isEnableTitle2 = rp::isPlayerBindAction();
                    if (!isEnableTitle2) {
                        isEnableTitle2 = rp::isPlayerSwim((al::LiveActor*)isEnableTitle2);
                        if (!isEnableTitle2) goto L7B;
                    }
                }
                if (rp::isPlayerNotOnDamageFloor((al::LiveActor*)isEnableTitle2)) goto L7E;
            }
        }
    L7B:;
        rp::disableButton(host->mButtonGroup, j);
    L7E:;
    }
    al::setNerve((al::LiveActor*)host, &sPauseMenuNrvSelect);
}

PauseMenu::PauseMenu(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name), mButtonGroup(NULL), mUpperLayout(NULL), mConfirmWindow(NULL),
      mIsDisableCourseSelect(false), mIsDisableTitle(false)
{
    initNerve(&sPauseMenuNrvSelect, 0);
    al::initLayoutActor(this, info, "PauseMenu", NULL);
    mUpperLayout = al::createLayoutAppearWait("\203\174\201\133\203\131\203\201\203\152\203\205\201\133[\217\343]" /* ポーズメニュー[上] */, "HeadPause", info);
    al::createPaneGroup(this, "InOut", 1);
    mButtonGroup = rp::createButtonGroupUseCursor(info);
    rp::addButton(mButtonGroup, this, "Button1", "\203\173\203\136\203\223\201\106\203\122\203\223\203\145\203\102\203\152\203\205\201\133" /* ボタン：コンティニュー */, 0, "PauseMenuButton");
    rp::addButton(mButtonGroup, this, "Button2", "\203\173\203\136\203\223\201\106\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* ボタン：コースセレクト */, 1, "PauseMenuButton");
    rp::addButton(mButtonGroup, this, "Button3", "\203\173\203\136\203\223\201\106\203\136\203\103\203\147\203\213" /* ボタン：タイトル */, 2, "PauseMenuButton");
}

void PauseMenuNrvConfirmTitle::execute(al::NerveKeeper* a1)
{
    PauseMenu* host = (PauseMenu*)a1->mHost;
    if (!host->updateConfirm(&sPauseMenuNrvEndTitle)) return;
    host->mButtonGroup->select(2);
}

void PauseMenuNrvEnd::execute(al::NerveKeeper* a1)
{
    PauseMenu* host = (PauseMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        host->mButtonGroup->pause();
        host->mUpperLayout->end();
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->kill();
}

void PauseMenuNrvConfirmCourseSelect::execute(al::NerveKeeper* a1)
{
    PauseMenu* host = (PauseMenu*)a1->mHost;
    if (!host->updateConfirm(&sPauseMenuNrvEndCourseSelect)) return;
    host->mButtonGroup->select(1);
}
