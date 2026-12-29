#include "Sequence/ProductStateOpeningDestroyDemoScene.hpp"

#include "Item/ItemStockDirectorStock.hpp"
#include "Scene/DemoScene.hpp"
#include "Sequence/ProductStateOpening.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

void ProductStateOpening::destroyDemoScene()
{
    DemoScene* demoScene = mDemoScene;
    if (!demoScene) return;
    delete demoScene;
    mDemoScene = NULL;
    sead::assignString(mDemoStageName, (const char*)data_003AE5C4);
    rp::freeSceneHeap(true);
}
