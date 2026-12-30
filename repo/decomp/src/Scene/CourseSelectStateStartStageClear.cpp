#include "Scene/CourseSelectStateStartStageClear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxSend.hpp"
#include "Scene/CourseSelectStateStart.hpp"

bool rp::isBestTimeUpdated()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    return gameDataHolder->mCommonData->mIsBestTimeUpdated;
}

void rp::resetBestTimeUpdated()
{
    getGameDataHolder()->mCommonData->mIsBestTimeUpdated = false;
}

void CourseSelectStateStartNrvStageClear::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host) && rp::isBestTimeUpdated()) {
        rp::sendMysteryBox(host->mMysteryBoxStreetPass);
        rp::resetBestTimeUpdated();
    }
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0, 0xA, 1);
    if (!host->updateDemoStageEnd(true, true)) return;
    host->setNerveStretchPathOrSave();
}
