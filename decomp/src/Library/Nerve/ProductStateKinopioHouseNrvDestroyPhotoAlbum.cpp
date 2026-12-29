#include "Library/Nerve/ProductStateKinopioHouseNrvDestroyPhotoAlbum.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/WipeBook.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateKinopioHouseNrvLoad.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/WipeBookNrvClose.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStateKinopioHouse.hpp"
#include "Sequence/ProductStateKinopioHouseParts.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void WipeBook::startCloseBook()
{
    al::startLayoutAnim(mUpperLayout, "Close");
    al::startLayoutAnim(mLowerLayout, "Close");
    mAudioKeeper->startSeByName("SeOjPhotoAlbumSlide", 0);
    al::setNerve((al::LiveActor*)this, &sWipeBookNrvClose);
}

void ProductStateKinopioHouseNrvDestroyPhotoAlbum::execute(al::NerveKeeper* a1)
{
    ProductStateKinopioHouse* host = (ProductStateKinopioHouse*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mProductSequence->clearCurrentScene();
        return;
    }
    PhotoAlbumScene* scene = host->mPhotoAlbumScene;
    if (scene) delete scene;
    host->mPhotoAlbumScene = NULL;
    rp::freeSceneHeap(true);
    host->mBookWipe->startCloseBook();
    host->mCheckpointIndex = 1;
    al::setNerve((al::LiveActor*)host, &sProductStateKinopioHouseNrvLoad);
}
