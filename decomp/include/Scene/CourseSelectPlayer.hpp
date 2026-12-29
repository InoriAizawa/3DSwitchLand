#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// The player on the course select, who runs from course to course.
// 0x40 bytes
class CourseSelectPlayer : public al::NerveExecutor
{
public:
    CourseSelectPlayer(const char* name, s32 courseIndex, s32 courseInterval); // 00188F18
    void init(al::ActorInitInfo* info); // 00188DA8
    sead::Vector3f& getTrans(); // 0032BD5C
    bool tryRun(s32 courseIndex, s32 isRunOn); // 00188BB4
    bool tryRunToWorld(s32 courseIndex); // 00188D58
    void update(); // 00188F08
    bool isWait(); // 002583BC
    bool isRunnable(); // 0032BBE4
    void calcNearestCourse(s32* courseIndex, f32* rate); // 002657D4
    bool isRunToWorld(); // 00257E0C
    f32 calcCoursePos(); // 0032BD38
    s32 getRunDirection(); // 0032BC20
    void startDemo(const char* actionName); // 0025818C
    void startRunFromWorld(bool isFromRight); // 00188CC0
    void startWait(); // 00188F0C
    f32 updateRun(); // 00212C38
    void startDemoExit(const char* actionName); // 00212358
    bool isDemoExitEnd(); // 0032BD00
    void hide(); // 002518C0
    void show(); // 00272ADC
    void setTargetCourse(s32 courseIndex, bool isRunOn); // 00256334

    al::LiveActor* mActor; // 8
    sead::Vector3f mTargetTrans; // C
    s32 mCourseIndex; // 18
    sead::Vector3f mStartTrans; // 1C
    s32 mPrevCourseIndex; // 28
    s32 mCourseInterval; // 2C
    s32 mRunStep; // 30
    const char* mWaitActionName; // 34
    const char* mDemoActionName; // 38
    bool mIsRunOn; // 3C
    u8 unk3D[0x3];
};
