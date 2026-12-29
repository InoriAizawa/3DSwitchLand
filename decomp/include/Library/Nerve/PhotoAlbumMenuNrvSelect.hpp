#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

class ButtonGroup;
class PhotoAlbumMenuNrvBack;
class PhotoAlbumMenuNrvSave;
class PhotoAlbumMenuNrvSelect;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class PhotoAlbumMenuNrvSelect : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0014ED10 v00

};

namespace rp { bool isButtonBusy(ButtonGroup* buttonGroup, s32 index); } // 00195D14

extern PhotoAlbumMenuNrvBack sPhotoAlbumMenuNrvBack;
extern PhotoAlbumMenuNrvSave sPhotoAlbumMenuNrvSave;
