#include "Sequence/ProductStateKinopioGameOverSoftReset.hpp"

#include "Scene/KinopioHouseScene.hpp"
#include "Sequence/ProductStateKinopioGameOver.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

void ProductStateKinopioGameOver::killForSoftReset()
{
    KinopioHouseScene* scene = mScene;
    if (!scene) return;
    delete scene;
    mScene = NULL;
    rp::freeSceneHeap(true);
}
