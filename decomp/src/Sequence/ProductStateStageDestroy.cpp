#include "Sequence/ProductStateStageDestroy.hpp"

#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "Scene/StageScene.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

void ProductStateStage::destroyScene()
{
    StageScene* stageScene = mStageScene;
    if (stageScene) {
        delete stageScene;
        mStageScene = NULL;
        rp::freeSceneHeap(true);
        al::tryPopSoundHeapLevel("\203\111\201\133\203\166\203\152\203\223\203\117" /* オープニング */);
    }
}
