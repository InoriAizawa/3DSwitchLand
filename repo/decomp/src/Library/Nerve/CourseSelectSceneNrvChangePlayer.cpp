#include "Library/Nerve/CourseSelectSceneNrvChangePlayer.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonLuigi.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/CourseSelectMap.hpp"
#include "Layout/CourseSelectWorldButton.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectSceneNrvExit.hpp"
#include "Library/Nerve/CourseSelectStateExitNrvChangePlayer.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "MapObj/RestartObj.hpp"
#include "Save/CourseState.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

bool CourseSelectLayout::isChangePlayer()
{
    s32 v2;
    s32 v4;
    ButtonLuigi* luigiButton = mLuigiButton;
    if (luigiButton->mButtonId != -1) {
        if (!rp::isLuigiUnlocked()) {
            v2 = -1;
        } else {
            v2 = rp::isPlayerLuigi() ^ 1;
        }
        if (v2 != luigiButton->mButtonId) {
            v4 = 1;
            return v4;
        }
    }
    v4 = 0;
    return v4;
}

void CourseSelectLayout::setActive(bool isActive)
{
    mMap->setActive(isActive);
    mWorldButton->validateButtons(isActive);

    mLuigiButton->mIsActive = isActive;
    if (isActive && mLuigiButton->mButtonId != -1) {
        mLuigiButton->mButtonGroup->validateButtons();
    } else {
        mLuigiButton->mButtonGroup->invalidateButtons();
    }
}

void CourseSelectWorldButton::validateButtons(bool isValid)
{
    unk3C = isValid;
    ButtonGroup* buttonGroup = mButtonGroup;
    if (!isValid) {
        buttonGroup->invalidateButtons();
        return;
    }
    buttonGroup->resetButtons();
    updateWorlds();
}

void CourseSelectStateExit::setChangePlayer()
{
    al::setNerve((al::LiveActor*)this, &sCourseSelectStateExitNrvChangePlayer);
}

void CourseSelectSceneNrvChangePlayer::execute(al::NerveKeeper* a1)
{
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) host->mLayout->setActive(false);
    host->updateActors(1);
    if (!host->mLayout->isChangePlayer()) return;
    host->mStateExit->setChangePlayer();
    al::setNerve((al::LiveActor*)host, &sCourseSelectSceneNrvExit);
}
