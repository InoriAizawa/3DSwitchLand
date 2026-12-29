#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "System/SafeString.hpp"

class DemoScene;
class ProductSequence;
namespace al { class AsyncFunctorThread; }
namespace al { class InitializeThread; }

// 0x20 bytes
class ProductStateOpening : public al::NerveStateBase
{
public:
    ProductStateOpening(ProductSequence* sequence); // 001904D0
    virtual void init(); // 00190398 v0C
    virtual void appear(); // 0019046C v10
    bool isEnableSoftReset(); // 0032C7D4
    void destroyDemoScene(); // 00190350
    void end(); // 00190480
    void loadSound(); // 0019032C

    ProductSequence* mProductSequence; // C
    sead::FixedSafeString<64>* mDemoStageName; // 10
    DemoScene* mDemoScene; // 14
    al::InitializeThread* mInitThread; // 18
    al::AsyncFunctorThread* mSoundLoadThread; // 1C
};
