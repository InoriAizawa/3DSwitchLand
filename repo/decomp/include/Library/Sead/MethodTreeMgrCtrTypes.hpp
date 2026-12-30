#pragma once

#include "Library/Sead/MethodTreeMgr.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_003DA678_108;
struct S_C_003DA678_158;
struct S_C_003DA678_1A8;
struct S_C_003DA678_1F8;
struct S_C_003DA678_248;
struct S_C_003DA678_298;
struct S_C_003DA678_2E8;
struct S_C_003DA678_338;
struct S_C_003DA678_388;
struct S_C_003DA678_68;
struct S_C_003DA678_B8;
namespace sead { class MethodTreeMgrCtr; }

// 0x4 bytes, as far as is known
struct S_C_003DA678_68
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_158
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_B8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_108
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_1A8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_1F8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_248
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_2E8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_338
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_388
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003DA678_298
{
    s32* unk0; // 0
};

// 0x394 bytes, as far as is known
class sead::MethodTreeMgrCtr : public sead::MethodTreeMgr
{
public:
    SEAD_RTTI_OVERRIDE(sead::MethodTreeMgrCtr, sead::MethodTreeMgr);
    MethodTreeMgrCtr(); // 002E313C
    virtual void attachMethod(s32 methodType, sead::MethodTreeNode* node); // 00222B20 v0C
    virtual void pauseAll(bool isPaused); // 002E2FE0 v14
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf18() { return 0; } // never called: not in the game, v18

    sead::MethodTreeNode mRootCalcNode; // 20
    sead::MethodTreeNode mSysCalcNode; // 70
    sead::MethodTreeNode mAppCalcNode; // C0
    sead::MethodTreeNode mTopRootDrawNode; // 110
    sead::MethodTreeNode mTopSysDrawNode; // 160
    sead::MethodTreeNode mTopAppDrawNode; // 1B0
    sead::MethodTreeNode mTopAppDrawFinalNode; // 200
    sead::MethodTreeNode mBottomRootDrawNode; // 250
    sead::MethodTreeNode mBottomSysDrawNode; // 2A0
    sead::MethodTreeNode mBottomAppDrawNode; // 2F0
    sead::MethodTreeNode mBottomAppDrawFinalNode; // 340
    bool mIsSysDrawOnBottom; // 390
    bool mIsAppDrawOnBottom; // 391
    u8 unk392[0x2];
};
