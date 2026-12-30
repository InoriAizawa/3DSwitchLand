#include "Sequence/ProductStateEndingDestroyDemoScene.hpp"

#include "Item/ItemStockDirectorStock.hpp"
#include "Scene/DemoScene.hpp"
#include "Sequence/ProductStateEnding.hpp"
#include "Sequence/ProductStateEndingParts.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

void ProductStateEnding::destroyDemoScene()
{
    DemoScene* demoScene = mDemoScene;
    if (!demoScene) return;
    delete demoScene;
    mDemoScene = NULL;
    sead::assignString(mDemoStageName, (const char*)data_003AE2A0);
    rp::freeSceneHeap(true);
}
