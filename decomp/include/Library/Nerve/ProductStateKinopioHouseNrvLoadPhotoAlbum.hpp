#pragma once

#include "Library/Nerve/NerveTypes.hpp"

class WipeBookNrvIn;
namespace al { class NerveKeeper; }

// 0x4 bytes, as far as is known
class ProductStateKinopioHouseNrvLoadPhotoAlbum : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0037238C v00

};

extern WipeBookNrvIn sWipeBookNrvIn;
