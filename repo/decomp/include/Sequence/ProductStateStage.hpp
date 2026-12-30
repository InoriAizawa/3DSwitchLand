#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

class CounterMarioInfo;
class ProductSequence;
class ProductStageStartParam;
class StageScene;
class WipeCurtain;
namespace al { class AudioKeeper; }
namespace al { class InitializeThread; }
namespace al { class LayoutInitInfo; }
namespace al { class WipeSimple; }

// Plays a course: closes the curtain, creates the scene in a thread of its own, plays it and destroys it.
// 0x3c bytes
class ProductStateStage : public al::NerveStateBase
{
public:
    ProductStateStage(ProductSequence* productSequence, ProductStageStartParam* startParam, const al::LayoutInitInfo& info); // 00183798
    virtual void init(); // 001836B4 v0C
    virtual void appear(); // 00183714 v10
    bool isEnableSoftReset(); // 0032B744
    void exeLoad(); // 00182EBC
    void destroyScene(); // 00183654
    void killForSoftReset(); // 00183738
    bool isEndByClear(); // 0032B760
    bool isEndByGameOver(); // 0032B708
    bool isEndByGameOverEnd(); // 0032B738
    bool isEndByGoBackCourseSelect(); // 0032B72C
    bool isEndByGoBackTitle(); // 0032B720
    bool isEndByLastClear(); // 0032B76C
    bool isEndByWorldWarp(); // 0032B714
    void startSceneInit(ProductStageStartParam* startParam); // 002574BC

    ProductSequence* mProductSequence; // C
    ProductStageStartParam* mStartParam; // 10
    ProductStageStartParam* mNextStartParam; // 14
    StageScene* mStageScene; // 18
    al::InitializeThread* mInitializeThread; // 1C
    WipeCurtain* mWipeCurtain; // 20
    al::WipeSimple* mWipeCurtainLower; // 24
    CounterMarioInfo* mRetryInfo; // 28
    s32 mTimeLeft; // 2C
    s32 mClearTime; // 30
    bool mIsBestTime; // 34
    bool mIsKoopaLastDoor; // 35
    u8 unk36[0x2];
    al::AudioKeeper* mAudioKeeper; // 38
};
