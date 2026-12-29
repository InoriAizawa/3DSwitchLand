#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/PhotoAlbumMenu.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvSave.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvSelect.hpp"
#include "Scene/PhotoAlbumScene.hpp"

void PhotoAlbumMenu::restartSelect()
{
    if (!al::isNerve((al::LiveActor*)this, &sPhotoAlbumMenuNrvSave)) return;
    rp::enableButton(mButtonGroup, 1);
    rp::enableButton(mButtonGroup, 0);
    rp::enableButton(mButtonGroup, 3);
    updatePage();
    al::setNerve((al::LiveActor*)this, &sPhotoAlbumMenuNrvSelect);
}
