#include "Sequence/ProductStateCourseSelectSoftReset.hpp"

#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/ButtonGroupValidate.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "Library/Sound/SoundResourceLoaderIsExistLevel.hpp"
#include "Save/GameDataFileCoin.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/DemoScene.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

void ProductStateCourseSelect::killForSoftReset()
{
    CourseSelectScene* scene = mScene;
    if (scene) {
        delete scene;
        mScene = NULL;
        al::destroyCourseSelectResource();
        if ((al::isExistSoundResourceLevel("\203\126\201\133\203\223" /* シーン */) ^ 1) != 0) al::tryPopSoundHeapLevel("\203\111\201\133\203\166\203\152\203\223\203\117" /* オープニング */);
    }
    DemoScene* demoScene = mDemoScene;
    if (!demoScene) return;
    delete demoScene;
    mDemoScene = NULL;
    sead::assignString(mDemoStageName, (const char*)data_003AE194);
    rp::freeSceneHeap(true);
}

void ProductStateCourseSelect::addPlayerLeft(s32 timeLeft)
{
    s32 playerLeftNum = rp::getPlayerLeftNum();
    s32 addNum = mStageClearInfo->setTimeLeft(timeLeft, playerLeftNum);
    if (addNum <= 0) return;
    rp::addPlayerLeft(addNum);
}
