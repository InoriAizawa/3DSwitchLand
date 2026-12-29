#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class ProductSequence;
class ProductStageStartParam;
class StageScene;
namespace al { class AudioKeeper; }
namespace al { class InitializeThread; }

// A mystery box: loads its little course while the box is closed on the screen, plays it and saves how it went.
// 0x24 bytes
class ProductStateMysteryBox : public al::NerveStateBase
{
public:
    ProductStateMysteryBox(ProductSequence* sequence, ProductStageStartParam* startParam); // 001A52D8
    virtual void init(); // 001A525C v0C
    virtual void appear(); // 001A52B8 v10
    bool isEnableSoftReset(); // 0032E048
    void exePlay(); // 001A4F2C
    void exeLoad(); // 001A50C4
    void destroyScene(); // 001A5224
    void forceKill(); // 001A52CC
    bool isEndByGameOver(); // 0032E030
    bool isEndByGameOverEnd(); // 0032E03C
    bool isEndByMiss(); // 0032E064

    ProductSequence* mProductSequence; // C
    ProductStageStartParam* mStartParam; // 10
    StageScene* mScene; // 14
    al::InitializeThread* mInitThread; // 18
    s32* mResult; // 1C
    al::AudioKeeper* mAudioKeeper; // 20
};
