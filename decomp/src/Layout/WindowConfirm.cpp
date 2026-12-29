#include "Layout/WindowConfirm.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/FileSelectFileUpdate.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WindowConfirmNrvAppear.hpp"
#include "Library/Nerve/WindowConfirmNrvCancel.hpp"
#include "Library/Nerve/WindowConfirmNrvDecide.hpp"
#include "Library/Nerve/WindowConfirmNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Save/WorldOpen.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern u8 data_003B2618[];

void WindowConfirm::appear()
{
    al::LayoutActor::appear();
    al::startPaneGroupAnim(this, "InOut", "Appear", 0);
    al::setNerve((al::LiveActor*)this, &sWindowConfirmNrvAppear);
}

void WindowConfirmNrvCancel::execute(al::NerveKeeper* a1)
{
    ((WindowConfirm*)a1->mHost)->exeEnd();
}

void WindowConfirm::exeEnd()
{
    rp::updateButtonGroup(mButtonGroup);
    if (al::isFirstStep(this)) {
        al::startPaneGroupAnim(this, "InOut", "End", 0);
        if (!al::isNerve((al::LiveActor*)this, &sWindowConfirmNrvDecide)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyConfirmNo");
        } else {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyConfirmYes");
        }
        rp::resetButtonGroup(mButtonGroup);
    }
    if (!al::isPaneGroupAnimEnd(this, "InOut", 0)) return;
    kill();
}

WindowConfirm::WindowConfirm(const char* name, al::LayoutInitInfo* info)
    : al::LayoutActor(name)
{
    mButtonGroup = NULL;
    initNerve(&sWindowConfirmNrvAppear, 0);
    al::initLayoutActor(this, *info, "WindowConfirm", NULL);
    al::initLayoutAudioKeeper(this, "WindowConfirm", 4);
    al::createPaneGroup(this, "InOut", 1);
    ButtonGroup* buttonGroup = rp::createButtonGroup(info);
    mButtonGroup = buttonGroup;
    rp::addButton(buttonGroup, this, "ButtonR", (const char*)data_003B2618, 0, "WindowConfirmButton");
    rp::addButton(mButtonGroup, this, "ButtonL", "\203\173\203\136\203\223\201\106\203\114\203\203\203\223\203\132\203\213" /* ボタン：キャンセル */, 1, "WindowConfirmButton");
}

void WindowConfirmNrvWait::execute(al::NerveKeeper* a1)
{
    WindowConfirm* host = (WindowConfirm*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (!rp::isButtonDecided(host->mButtonGroup, 1)) {
        if (!rp::isButtonDecided(host->mButtonGroup, 0)) {
            if (!al::isPadTriggerA(0)) {
                if (!al::isPadTriggerB(0)) return;
                rp::decideButton(host->mButtonGroup, 1);
                goto L9;
            }
            rp::decideButton(host->mButtonGroup, 0);
        }
        al::setNerve((al::LiveActor*)host, &sWindowConfirmNrvDecide);
        return;
    }
L9:;
    al::setNerve((al::LiveActor*)host, &sWindowConfirmNrvCancel);
}

void WindowConfirmNrvAppear::execute(al::NerveKeeper* a1)
{
    WindowConfirm* host = (WindowConfirm*)a1->mHost;
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->mButtonGroup->reset();
    al::setNerve((al::LiveActor*)host, &sWindowConfirmNrvWait);
}

void WindowConfirmNrvDecide::execute(al::NerveKeeper* a1)
{
    ((WindowConfirm*)a1->mHost)->exeEnd();
}
