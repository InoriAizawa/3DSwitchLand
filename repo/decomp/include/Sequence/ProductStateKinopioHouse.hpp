#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class KinopioHouseScene;
class PhotoAlbumScene;
class ProductSequence;
class ProductStageStartParam;
class WipeBook;
namespace al { class AudioKeeper; }
namespace al { class InitializeThread; }
namespace al { class LayoutInitInfo; }
namespace al { class Nerve; }

// Runs a Toad House, and the photo album that can be opened from it.
// 0x30 bytes
class ProductStateKinopioHouse : public al::NerveStateBase
{
public:
    ProductStateKinopioHouse(ProductSequence* productSequence, ProductStageStartParam* startParam, const al::LayoutInitInfo& info); // 001B630C
    virtual void init(); // 001B6208 v0C
    virtual void appear(); // 001B6268 v10
    bool isEnableSoftReset(); // 0032E880
    void reset(); // 001B62E0
    void killForSoftReset(); // 001B601C

    ProductSequence* mProductSequence; // C
    ProductStageStartParam* mStartParam; // 10
    KinopioHouseScene* mScene; // 14
    PhotoAlbumScene* mPhotoAlbumScene; // 18
    WipeBook* mBookWipe; // 1C
    al::InitializeThread* mInitThread; // 20
    al::Nerve* mNextNerve; // 24
    al::AudioKeeper* mAudioKeeper; // 28
    s32 mCheckpointIndex; // 2C
};
