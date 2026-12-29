#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"

class DemoStageStartParam;
class KinopioHouseScene;
class ProductSequence;
namespace al { class InitializeThread; }

// After a game over Toad shows one of ten hints, another one each time.
// 0x1c bytes
class ProductStateKinopioGameOver : public al::NerveStateBase
{
public:
    ProductStateKinopioGameOver(ProductSequence* productSequence); // 001B5FBC
    virtual void init(); // 001B5F68 v0C
    virtual void appear(); // 001B5F9C v10
    void startSceneInit(); // 001B5DB4
    bool isEnableSoftReset(); // 0032E864
    void killForSoftReset(); // 001B5D7C

    ProductSequence* mProductSequence; // C
    DemoStageStartParam* mStartParam; // 10
    KinopioHouseScene* mScene; // 14
    al::InitializeThread* unk18; // 18
};
