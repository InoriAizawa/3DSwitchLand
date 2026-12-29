#include "Layout/GameOverMenuParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/GameOverMenu.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/GameOverMenuNrvAppear.hpp"
#include "Library/Nerve/GameOverMenuNrvDecideContinue.hpp"
#include "Library/Nerve/GameOverMenuNrvDecideTitle.hpp"
#include "Library/Nerve/GameOverMenuNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Scene/StageSceneStateGameOverParts.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void GameOverMenu::kill()
{
    mButtonGroup->reset();
    al::LayoutActor::kill();
}

void GameOverMenu::appear()
{
    al::startPaneGroupAnim(this, "InOut", "Appear", 0);
    al::LayoutActor::appear();
    if (mIsTitleDisabled) rp::disableButton(mButtonGroup, 1);
    al::setNerve((al::LiveActor*)this, &sGameOverMenuNrvAppear);
    mIsEnd = false;
}

GameOverMenu::GameOverMenu(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\121\201\133\203\200\203\111\201\133\203\157\201\133\203\201\203\152\203\205\201\133" /* ゲームオーバーメニュー */)
{
    mHeader = NULL;
    mButtonGroup = NULL;
    mIsTitleDisabled = false;
    mIsEnd = false;
    initNerve(&sGameOverMenuNrvAppear, 0);
    al::initLayoutActor(this, info, "GameOverMenu", NULL);
    mHeader = new al::SimpleLayoutAppearWaitEnd("\203\121\201\133\203\200\203\111\201\133\203\157\201\133\203\201\203\152\203\205\201\133[\217\343]" /* ゲームオーバーメニュー[上] */, "HeadGameOver", info, NULL);
    al::createPaneGroup(this, "InOut", 1);
    ButtonGroup* buttonGroup = rp::createButtonGroupUseCursor(info);
    mButtonGroup = buttonGroup;
    rp::addButton(buttonGroup, this, "Button1", "\203\173\203\136\203\223\201\106\203\122\203\223\203\145\203\102\203\152\203\205\201\133" /* ボタン：コンティニュー */, 0, "GameOverMenuButtonRetry");
    rp::addButton(mButtonGroup, this, "Button2", "\203\173\203\136\203\223\201\106\203\136\203\103\203\147\203\213\202\326" /* ボタン：タイトルへ */, 1, "GameOverMenuButton");
}

void GameOverMenuNrvWait::execute(al::NerveKeeper* a1)
{
    GameOverMenu* host = (GameOverMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (rp::isButtonDecided(host->mButtonGroup, 0)) {
        al::setNerve((al::LiveActor*)host, &sGameOverMenuNrvDecideContinue);
        return;
    }
    if (!rp::isButtonDecided(host->mButtonGroup, 1)) return;
    al::setNerve((al::LiveActor*)host, &sGameOverMenuNrvDecideTitle);
}

void GameOverMenuNrvAppear::execute(al::NerveKeeper* a1)
{
    GameOverMenu* host = (GameOverMenu*)a1->mHost;
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->mButtonGroup->startFromFirst();
    al::setNerve((al::LiveActor*)host, &sGameOverMenuNrvWait);
}

void GameOverMenuNrvDecideTitle::execute(al::NerveKeeper* a1)
{
    GameOverMenu* host = (GameOverMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        host->mButtonGroup->pause();
    }
    if (al::isPaneGroupAnimEnd(host, "InOut", 0)) host->mIsEnd = true;
}

void GameOverMenuNrvDecideContinue::execute(al::NerveKeeper* a1)
{
    GameOverMenu* host = (GameOverMenu*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        host->mButtonGroup->pause();
    }
    if (al::isPaneGroupAnimEnd(host, "InOut", 0)) host->mIsEnd = true;
}
