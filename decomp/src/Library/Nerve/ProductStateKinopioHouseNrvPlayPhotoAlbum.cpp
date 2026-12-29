#include "Library/Nerve/ProductStateKinopioHouseNrvPlayPhotoAlbum.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeBook.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvDestroyPhotoAlbum.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeBookNrvOpen.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateKinopioHouse.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersWarpCube.hpp"

void WipeBook::startOpenBook()
{
    al::startLayoutAnim(mUpperLayout, "Open");
    al::startLayoutAnim(mLowerLayout, "Open");
    al::setNerve((al::LiveActor*)this, &sWipeBookNrvOpen);
}

void ProductStateKinopioHouseNrvPlayPhotoAlbum::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioHouse* host = (ProductStateKinopioHouse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mBookWipe->startOpenBook();
        host->mProductSequence->mCurrentScene = host->mPhotoAlbumScene;
        PhotoAlbumScene* scene = host->mPhotoAlbumScene;
        scene->appear();
    }
    PhotoAlbumScene* curScene = host->mPhotoAlbumScene;
    curScene->movement();
    if (host->mPhotoAlbumScene->mIsAlive) return;
    rp::requestCaptureScreen(host->mProductSequence);
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioHouseNrvDestroyPhotoAlbum);
}
