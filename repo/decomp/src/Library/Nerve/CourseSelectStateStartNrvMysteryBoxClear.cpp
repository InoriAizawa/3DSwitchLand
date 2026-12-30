#include "Library/Nerve/CourseSelectStateStartNrvMysteryBoxClear.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

void CourseSelectStateStartNrvMysteryBoxClear::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    if (al::isStep((al::IUseNerve*)host, 0xA)) host->mScene->mWorld->startMysteryBoxOut();
    if (al::isStep((al::IUseNerve*)host, 0x26)) host->mScene->mWorld->endMysteryBox();
    if (host->updateDemoStageEnd(false, true)) {
        ProductStageStartParam* startParam = host->mStartParam;
        s32 worldIndex_ = startParam->getWorldIndex();
        setMysteryBoxEmpty(host->mStartParam->calcSerialIndex(), worldIndex_);
        host->setNerveStretchPathOrSave();
    }
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0, 0xA, 1);
}
