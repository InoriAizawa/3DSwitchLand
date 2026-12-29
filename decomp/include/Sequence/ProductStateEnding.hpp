#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "System/SafeString.hpp"

class DemoScene;
class ProductSequence;
class ProductStageStartParam;
namespace al { class InitializeThread; }

// The end roll, the letter after it and the save. At the first time Luigi is unlocked and his letter follows.
// 0x20 bytes
class ProductStateEnding : public al::NerveStateBase
{
public:
    ProductStateEnding(ProductSequence* sequence, ProductStageStartParam* startParam); // 0018B1E4
    virtual void init(); // 0018B12C v0C
    virtual void appear(); // 0018B160 v10
    bool isEnableSoftReset(); // 0032C41C
    void destroyDemoScene(); // 0018B0E4
    void end(); // 0018B1D8

    ProductSequence* mProductSequence; // C
    ProductStageStartParam* mStartParam; // 10
    sead::FixedSafeString<64>* mDemoStageName; // 14
    DemoScene* mDemoScene; // 18
    al::InitializeThread* mInitThread; // 1C
};
