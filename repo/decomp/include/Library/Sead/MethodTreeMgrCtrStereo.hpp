#pragma once

#include "Library/Sead/MethodTreeMgrCtrTypes.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class MethodTreeMgrCtrStereo; }

// 0x4d4 bytes
class sead::MethodTreeMgrCtrStereo : public sead::MethodTreeMgrCtr
{
public:
    SEAD_RTTI_OVERRIDE(sead::MethodTreeMgrCtrStereo, sead::MethodTreeMgrCtr);
    MethodTreeMgrCtrStereo(); // 002DFA64
    virtual void attachMethod(s32 methodType, sead::MethodTreeNode* node); // 002DF97C v0C
    virtual void pauseAll(bool isPaused); // 002DF9F0 v14
    void calc(); // 002E2FC4
    void drawTopLeft(); // 002E2FD4
    void drawTopRight(); // 00221AD4
    void drawBottom(); // 002E2FCC

    sead::MethodTreeNode mRightRootDrawNode; // 394
    sead::MethodTreeNode mRightSysDrawNode; // 3E4
    sead::MethodTreeNode mRightAppDrawNode; // 434
    sead::MethodTreeNode mRightAppDrawFinalNode; // 484
};
