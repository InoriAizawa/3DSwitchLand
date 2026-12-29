#pragma once

#include "Library/Sead/FaderEvent.hpp"
#include "Library/Sead/FaderMode.hpp"
#include "Library/Sead/FaderState.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TaskDelegateSlot.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace sead { class FaderTaskBase; }
namespace sead { class TaskConstructArg; }

// Fades out, makes the next task or goes back to an earlier one, waits until it is ready and fades in.
// 0x1dc bytes, as far as is known
class sead::FaderTaskBase : public sead::TaskBase
{
public:
    FaderTaskBase(sead::TaskConstructArg* arg, const char* name); // 002DB988
    ~FaderTaskBase(); // 002DBBE0
    virtual void pauseCalc(bool isPaused); // 002DB920 v0C
    virtual void enter(); // 002DB550 v2C
    virtual void attachCalcImpl(); // 002DB2D4 v38
    virtual void detachCalcImpl(); // 002DB33C v40
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 002DB420 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual void updateFade(); // 002DB584 v54
    virtual void onFadeEvent(const FaderEvent& event); // 002DB2A4 v58
    virtual void calcFade(); // 002DB434 v5C
    void onTaskCreated_(sead::TaskBase* task); // 002DB2A8
    bool requestCreateTask(const sead::TaskCreateArg& arg); // 002DB344
    void calcCore_(); // 002DB588
    virtual void pauseCalcRec(bool isPaused) {} // never called: not in the game, v14

    FaderMode mMode; // 6C
    u8 unk6D[0x3];
    sead::TaskBase* mCreatedTask; // 70
    sead::TaskCreateArg mCreateArg; // 74
    sead::TaskBase* mNextTask; // E4
    sead::TaskDelegateSlot mCreatedSlot; // E8
    sead::MethodTreeNode mMethodTreeNode; // 124
    sead::MethodTreeNode mCalcCoreNode; // 174
    s32 mFrame; // 1C4
    s32 mFadeOutEndFrame; // 1C8
    s32 mWaitEndFrame; // 1CC
    s32 mFadeInEndFrame; // 1D0
    f32 mFadeRate; // 1D4
    bool mIsTaskReady; // 1D8
    FaderState mState; // 1D9
    u8 unk1DA[0x2];
};
