#pragma once

#include "Types.hpp"

class ProductStateKinopioHouseNrvLoad;
class ProductStateKinopioHouseNrvLoadPhotoAlbum;
class WipeBookNrvOut;

namespace rp { void beginKinopioHousePresent(const char* stageName, s32 serialIndex); } // 0016BFB0

extern ProductStateKinopioHouseNrvLoad sProductStateKinopioHouseNrvLoad;
extern ProductStateKinopioHouseNrvLoadPhotoAlbum sProductStateKinopioHouseNrvLoadPhotoAlbum;
extern WipeBookNrvOut sWipeBookNrvOut;
