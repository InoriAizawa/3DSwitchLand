#include "Library/Nerve/KinopioHouseSceneNrvPhotoAlbum.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Scene/KinopioHouseScene.hpp"

void KinopioHouseSceneNrvPhotoAlbum::execute(al::NerveKeeper* a1)
{
    KinopioHouseScene* host = (KinopioHouseScene*)a1->mHost;
    host->kill();
}
