#pragma once

#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_003D9724_B4;
namespace sead { class CalculateTask; }
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_C_003D9724_B4
{
    s32* unk0; // 0
};

// 0xbc bytes, as far as is known
class sead::CalculateTask : public sead::TaskBase
{
public:
    SEAD_RTTI_OVERRIDE(sead::CalculateTask, sead::TaskBase);
    CalculateTask(const sead::TaskConstructArg& arg, const char* name); // 002DABC8
    ~CalculateTask(); // 002DACEC
    virtual void pauseCalc(bool isPaused); // 0028CB68 v0C
    virtual void pauseDraw(bool isPaused); // 002DABC4 v10
    virtual void attachCalcImpl(); // 002DAB1C v38
    virtual void attachDrawImpl(); // 002DABA8 v3C
    virtual void detachCalcImpl(); // 00223A10 v40
    virtual void detachDrawImpl(); // 002DABAC v44
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 002DABB0 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual void calc(); // 002DABC0 v54
    virtual void pauseCalcRec(bool isPaused) {} // never called: not in the game, v14
    virtual void pauseDrawRec(bool isPaused) {} // never called: not in the game, v18
    virtual s32 vf48() { return 0; } // never called: not in the game, v48

    sead::MethodTreeNode mCalcNode; // 6C
};
