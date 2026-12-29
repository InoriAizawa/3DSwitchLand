#pragma once

#include "Library/Sead/CriticalSection.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class MethodTreeMgr; }
namespace sead { class MethodTreeNode; }

// 0x20 bytes, as far as is known
class sead::MethodTreeMgr
{
public:
    SEAD_RTTI_BASE(sead::MethodTreeMgr);
    MethodTreeMgr(); // 002DBF0C
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void attachMethod(s32 methodType, sead::MethodTreeNode* node) = 0; // v0C
    virtual s32 vf10() = 0; // v10
    virtual void pauseAll(bool isPaused) = 0; // v14
    virtual s32 vf18() = 0; // v18

    sead::CriticalSection mCriticalSection; // 4
};
