#include "Library/Nerve/CourseSelectStateStartNrvMysteryBoxMiss.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

void CourseSelectStateStartNrvMysteryBoxMiss::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    CourseSelectPlayer* player = host->mScene->mPlayer;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        player->hide();
        host->mCinemaFrame->startWait();
    }
    if (al::isStep((al::IUseNerve*)host, 0xA)) {
        player->show();
        player->startDemo("DemoMysteryBoxDown");
        host->mScene->mWorld->startMysteryBoxOut();
    }
    if (al::isStep((al::IUseNerve*)host, 0x36)) host->mScene->mWorld->endMysteryBox();
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0, 0xA, 1);
    if (!al::isStep((al::IUseNerve*)host, 0x48)) return;
    ProductStageStartParam* startParam = host->mStartParam;
    s32 worldIndex_ = startParam->getWorldIndex();
    setMysteryBoxEmpty(host->mStartParam->calcSerialIndex(), worldIndex_);
    host->setNerveStretchPathOrSave();
}
