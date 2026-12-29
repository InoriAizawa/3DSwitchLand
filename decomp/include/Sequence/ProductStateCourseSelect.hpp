#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Sequence/CourseSelectReturnType.hpp"
#include "Sequence/CourseSelectStartType.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CounterMarioInfo;
class CourseSelectScene;
class DemoScene;
class DualWipe;
class ProductSequence;
class ProductStageStartParam;
class StageClearInfo;
namespace al { class AudioKeeper; }
namespace al { class InitializeThread; }
namespace al { class LayoutInitInfo; }

// Loads and runs the course select; how it starts depends on what the player comes from.
// 0x40 bytes
class ProductStateCourseSelect : public al::NerveStateBase
{
public:
    ProductStateCourseSelect(ProductSequence* productSequence, ProductStageStartParam* startParam, const al::LayoutInitInfo& info); // 001B5C04
    virtual void init(); // 001B58A0 v0C
    virtual void appear(); // 001B591C v10
    virtual void control(); // 001B5B2C v1C
    bool isEndToTitle(); // 0032E780
    bool isEnableSoftReset(); // 0032E78C
    void reset(); // 001B5B34
    void setClearTime(s32 clearTime, bool isBestTime); // 0018C778
    void addPlayerLeft(s32 timeLeft); // 001B52D0
    void killForSoftReset(); // 001B521C
    void exeLoadDemo(); // 001B577C
    void startLoadScene(); // 002123CC

    ProductSequence* mProductSequence; // C
    CourseSelectReturnType mReturnType; // 10
    ProductStageStartParam* mStartParam; // 14
    sead::FixedSafeString<64>* mDemoStageName; // 18
    CourseSelectScene* mScene; // 1C
    DemoScene* mDemoScene; // 20
    al::InitializeThread* mInitThread; // 24
    StageClearInfo* mStageClearInfo; // 28
    CounterMarioInfo* mCounterMarioInfo; // 2C
    DualWipe* mMarioWipe; // 30
    DualWipe* mLuigiWipe; // 34
    al::AudioKeeper* mAudioKeeper; // 38
    CourseSelectStartType mStartType; // 3C
};
