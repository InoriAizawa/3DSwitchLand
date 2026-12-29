#pragma once

#include "Library/Sead/PauseFlagCallback.hpp"
#include "Library/Sead/TaskCtrTypes.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_003DAA88_1A4;
namespace sead { class TaskConstructArg; }
namespace sead { class TaskCtrStereo; }

// 0x4 bytes, as far as is known
struct S_C_003DAA88_1A4
{
    s32* unk0; // 0
};

// 0x1ac bytes, as far as is known
class sead::TaskCtrStereo : public sead::TaskCtr
{
public:
    SEAD_RTTI_OVERRIDE(sead::TaskCtrStereo, sead::TaskCtr);
    TaskCtrStereo(const sead::TaskConstructArg& arg, const char* name); // 00104F48
    ~TaskCtrStereo(); // 002F2C80
    virtual void pauseDraw(bool isPaused); // 002F2C0C v10
    virtual void attachDrawImpl(); // 002F2B4C v3C
    virtual void detachDrawImpl(); // 002F2BE0 v44
    virtual sead::MethodTreeNode* getMethodTreeNode(s32 methodType); // 0021E794 v4C
    virtual void drawTop(); // 002F2BF8 v58
    virtual void drawTopLeft(); // 002F2C04 v60
    virtual void drawTopRight(); // 002F2C08 v64

    sead::MethodTreeNode mTopRightDrawNode; // 15C
};
