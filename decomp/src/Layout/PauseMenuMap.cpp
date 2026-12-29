#include "Layout/PauseMenuMapParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PauseMenuMap.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAppearWait.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PauseMenuMapNrvAppear.hpp"
#include "Library/Nerve/PauseMenuMapNrvEnd.hpp"
#include "Library/Nerve/PauseMenuMapNrvSaveEnd.hpp"
#include "Library/Nerve/PauseMenuMapNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScenePause.hpp"
#include "Scene/SceneUtil.hpp"
#include "Types.hpp"

void PauseMenuMap::kill()
{
    al::LayoutAppearWait* upperLayout = mUpperLayout;
    upperLayout->kill();
    mButtonGroup->kill();
    al::LayoutActor::kill();
}

void PauseMenuMap::appear()
{
    al::LayoutActor::appear();
    al::LayoutAppearWait* upperLayout = mUpperLayout;
    upperLayout->appear();
    al::setNerve((al::LiveActor*)this, &sPauseMenuMapNrvAppear);
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyPauseOn");
}

PauseMenuMap::PauseMenuMap(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name), mButtonGroup(NULL), mUpperLayout(NULL), unk38(0)
{
    initNerve(&sPauseMenuMapNrvWait, 0);
    al::initLayoutActor(this, info, "PauseMenuMap", NULL);
    mUpperLayout = al::createLayoutAppearWait("\203\174\201\133\203\131\203\201\203\152\203\205\201\133[\217\343]" /* ポーズメニュー[上] */, "HeadPause", info);
    al::createPaneGroup(this, "InOut", 1);
    mButtonGroup = rp::createButtonGroupUseCursor(info);
    rp::addButton(mButtonGroup, this, "Button1", "\203\173\203\136\203\223\201\106\203\122\203\223\203\145\203\102\203\152\203\205\201\133" /* ボタン：コンティニュー */, 0, "PauseMenuButton");
    rp::addButton(mButtonGroup, this, "Button2", "\203\173\203\136\203\223\201\106\203\132\201\133\203\165\203\107\203\223\203\150" /* ボタン：セーブエンド */, 1, "PauseMenuButtonSave");
}

void PauseMenuMapNrvWait::execute(al::NerveKeeper* a1)
{
    PauseMenuMap* host = (PauseMenuMap*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (!rp::isButtonDecided(host->mButtonGroup, 0)) {
        if (rp::isButtonDecided(host->mButtonGroup, 1)) {
            al::setNerve((al::LiveActor*)host, &sPauseMenuMapNrvSaveEnd);
            return;
        }
        if (al::isPadTriggerB(0) || al::isPadTriggerY(0) || rp::isPadTriggerStartOrSelect(0)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyPauseOff");
            rp::decideButton(host->mButtonGroup, 0);
            al::setNerve((al::LiveActor*)host, &sPauseMenuMapNrvEnd);
        }
    } else {
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyPauseOff");
        al::setNerve((al::LiveActor*)host, &sPauseMenuMapNrvEnd);
    }
}

void PauseMenuMapNrvAppear::execute(al::NerveKeeper* a1)
{
    PauseMenuMap* host = (PauseMenuMap*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "Appear", 0);
        for (s32 i = 0; i < 2; i++) {
        }
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->mButtonGroup->startFromFirst();
    al::setNerve((al::LiveActor*)host, &sPauseMenuMapNrvWait);
}

void PauseMenuMapNrvSaveEnd::execute(al::NerveKeeper* a1)
{
    PauseMenuMap* host = (PauseMenuMap*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        host->mButtonGroup->invalidateButtons();
        host->mUpperLayout->end();
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->kill();
}

void PauseMenuMapNrvEnd::execute(al::NerveKeeper* a1)
{
    PauseMenuMap* host = (PauseMenuMap*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    if (al::isFirstStep(host)) {
        al::startPaneGroupAnim(host, "InOut", "End", 0);
        host->mButtonGroup->invalidateButtons();
        host->mUpperLayout->end();
    }
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    host->kill();
}
