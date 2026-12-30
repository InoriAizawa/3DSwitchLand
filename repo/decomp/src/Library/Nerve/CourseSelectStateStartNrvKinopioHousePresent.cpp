#include "Library/Nerve/CourseSelectStateStartNrvKinopioHousePresent.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Types.hpp"

void setKinopioHousePresentEmpty(s32 serialIndex)
{
    getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex)->setEmpty();
}

void CourseSelectStateStartNrvKinopioHousePresent::execute(al::NerveKeeper* a1)
{
    CourseSelectStateStart* host = (CourseSelectStateStart*)a1->mHost;
    host->updateDemoStageEnd(true, true);
    if (al::isStep((al::IUseNerve*)host, 0x26)) host->mScene->mWorld->endMysteryBox();
    al::holdSeVolume("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\211\271\227\312\211\272\202\260" /* コースセレクト音量下げ */, 0, 0xA, 1);
    if (!al::isStep((al::IUseNerve*)host, 0x41)) return;
    setKinopioHousePresentEmpty(host->mStartParam->calcSerialIndex());
    host->setNerveStretchPathOrSave();
}
