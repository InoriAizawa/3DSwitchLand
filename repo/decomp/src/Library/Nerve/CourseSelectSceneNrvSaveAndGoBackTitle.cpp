#include "Library/Nerve/CourseSelectSceneNrvSaveAndGoBackTitle.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Save/GameDataFileWrite.hpp"
#include "Save/SaveDataAccess.hpp"
#include "Save/SaveDataAccessSequenceLayout.hpp"
#include "Save/SaveDataAccessSequenceStartSave.hpp"
#include "Scene/CourseSelectScene.hpp"

void CourseSelectSceneNrvSaveAndGoBackTitle::execute(al::NerveKeeper* a1)
{
    CourseSelectScene* host = (CourseSelectScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mLayout->setActive(false);
        rp::setCurrentCourseIndex(host->mCursor->calcSerialIndex());
        rp::startSaveDataSave("SaveData_Save", true);
    }
    al::holdSeVolume("\203\132\201\133\203\165\202\265\202\304\203\136\203\103\203\147\203\213\202\311\226\337\202\351" /* セーブしてタイトルに戻る */, 0, 0, 3);
    host->updateActors(1);
    if (!rp::updateSaveDataAccess() || isAliveSaveDataAccessLayout() || !al::isGreaterEqualStep((al::IUseNerve*)host, 0x1E)) return;
    host->kill();
}
