#include "Library/Nerve/PhotoAlbumMenuNrvBack.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/PhotoAlbumMenu.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvBackEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

void PhotoAlbumMenuNrvBack::execute(al::NerveKeeper* a1)
{
    PhotoAlbumMenu* host = (PhotoAlbumMenu*)a1->mHost;
    if (!al::isGreaterEqualStep(host, 0xA)) return;
    al::setNerve((al::LiveActor*)host, &sPhotoAlbumMenuNrvBackEnd);
}
