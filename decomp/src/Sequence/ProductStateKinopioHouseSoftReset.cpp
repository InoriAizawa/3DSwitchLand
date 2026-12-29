#include "Sequence/ProductStateKinopioHouseSoftReset.hpp"

#include "Scene/KinopioHouseScene.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Sequence/ProductStateKinopioHouse.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Types.hpp"

void ProductStateKinopioHouse::killForSoftReset()
{
    KinopioHouseScene* scene = mScene;
    if (scene) {
        delete scene;
        mScene = NULL;
        rp::freeSceneHeap(true);
    }
    PhotoAlbumScene* photoAlbumScene = mPhotoAlbumScene;
    if (!photoAlbumScene) return;
    delete photoAlbumScene;
    mPhotoAlbumScene = NULL;
    rp::freeSceneHeap(true);
}
