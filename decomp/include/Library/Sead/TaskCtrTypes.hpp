#pragma once

#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_003D9B04_104;
struct S_C_003D9B04_154;
struct S_C_003D9B04_B4;
namespace sead { class TaskConstructArg; }
namespace sead { class TaskCtr; }

// 0x4 bytes, as far as is known
struct S_C_003D9B04_B4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D9B04_104
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D9B04_154
{
    s32* unk0; // 0
};

// 0x15c bytes, as far as is known
class sead::TaskCtr : public sead::TaskBase
{
public:
    SEAD_RTTI_OVERRIDE(sead::TaskCtr, sead::TaskBase);
    TaskCtr(const sead::TaskConstructArg& arg, const char* name); // 00105B44
    ~TaskCtr(); // 002DD60C
    virtual void pauseCalc(bool isPaused); // 002DD4C0 v0C
    virtual void pauseDraw(bool isPaused); // 002DD528 v10
    virtual void attachCalcImpl(); // 002DD334 v38
    virtual void attachDrawImpl(); // 002DD3C0 v3C
    virtual void detachCalcImpl(); // 002DD490 v40
    virtual void detachDrawImpl(); // 002DD498 v44
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0021E7D4 v4C
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual void calc(); // 002DD4B4 v54
    virtual void drawTop(); // 002DD4BC v58
    virtual void drawBottom(); // 002DD4B8 v5C
    virtual void pauseCalcRec(bool isPaused) {} // never called: not in the game, v14
    virtual void pauseDrawRec(bool isPaused) {} // never called: not in the game, v18
    virtual s32 vf48() { return 0; } // never called: not in the game, v48

    sead::MethodTreeNode mCalcNode; // 6C
    sead::MethodTreeNode mTopDrawNode; // BC
    sead::MethodTreeNode mBottomDrawNode; // 10C
};

inline sead::TaskCtr::~TaskCtr()
{

}
