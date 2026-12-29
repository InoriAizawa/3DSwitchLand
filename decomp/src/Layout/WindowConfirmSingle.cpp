#include "Layout/WindowConfirmSingleParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WindowConfirmSingleNrvAppear.hpp"
#include "Library/Nerve/WindowConfirmSingleNrvEnd.hpp"
#include "Library/Nerve/WindowConfirmSingleNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Npc/KinopioTelescopeStateWaitFoundIsFound.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Raw.hpp"
#include "Save/WorldOpen.hpp"
#include "System/StaticInitializersCounterCoinController.hpp"
#include "Types.hpp"

void WindowConfirmSingle::appear()
{
    al::LayoutActor::appear();
    al::startPaneGroupAnim(this, "InOut", "Appear", 0);
    al::setNerve((al::LiveActor*)this, &sWindowConfirmSingleNrvAppear);
}

WindowConfirmSingle::WindowConfirmSingle(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name)
{
    mButtonGroup = NULL;
    al::initLayoutActor(this, info, "WindowConfirmSingle", NULL);
    al::initLayoutAudioKeeper(this, "WindowConfirm", 4);
    initNerve(&sWindowConfirmSingleNrvAppear, 0);
    al::createPaneGroup(this, "InOut", 1);
    ButtonGroup* buttonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    mButtonGroup = buttonGroup;
    rp::addButton(buttonGroup, this, "Button", (const char*)data_003B26FC, 0, "WindowConfirmButton");
}

void WindowConfirmSingleNrvWait::execute(al::NerveKeeper* a1)
{
    WindowConfirmSingle* host = (WindowConfirmSingle*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    bool isDecidePad = al::isPadTriggerA(0);
    ButtonGroup* buttonGroup = host->mButtonGroup;
    if (!isDecidePad) {
        if (!rp::isButtonDecided(buttonGroup, 0)) return;
    } else {
        rp::decideButton(buttonGroup, 0);
    }
    al::setNerve((al::LiveActor*)host, &sWindowConfirmSingleNrvEnd);
}

void WindowConfirmSingleNrvAppear::execute(al::NerveKeeper* a1)
{
    WindowConfirmSingle* host = (WindowConfirmSingle*)a1->mHost;
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->mButtonGroup->reset();
    al::setNerve((al::LiveActor*)host, &sWindowConfirmSingleNrvWait);
}

void WindowConfirmSingleNrvEnd::execute(al::NerveKeeper* a1)
{
    WindowConfirmSingle* host = (WindowConfirmSingle*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyConfirmYes");
        rp::resetButtonGroup(host->mButtonGroup);
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->kill();
}
