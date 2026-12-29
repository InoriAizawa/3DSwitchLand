#pragma once

#include "Library/Sead/MethodTreeNodeDelegateTypes.hpp"
#include "Library/Sead/TreeNodeClear.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_003D9BD8_14;
struct S_C_003D9BD8_14_10;
struct S_C_003D9BD8_14_10_14;
struct S_C_003D9BD8_14_10_18;
struct S_C_003D9BD8_18;
namespace sead { class CriticalSection; }
namespace sead { class MethodTreeNode; }
namespace sead { class PauseFlagCallback; }

// 0x14 bytes, as far as is known
struct S_C_003D9BD8_14
{
    u8 unk0[0x10];
    S_C_003D9BD8_14_10* unk10; // 10
};

// 0x40 bytes, as far as is known
struct S_C_003D9BD8_14_10
{
    u8 unk0[0x14];
    S_C_003D9BD8_14_10_14* unk14; // 14
    S_C_003D9BD8_14_10_18* unk18; // 18
    u8 unk1C[0x20];
    s32 unk3C; // 3C
};

// 0x14 bytes, as far as is known
struct S_C_003D9BD8_14_10_14
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_C_003D9BD8_14_10_18
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_C_003D9BD8_18
{
    u8 unk0[0x10];
    S_C_003D9BD8_18* unk10; // 10
};

// 0x4 bytes, as far as is known
class sead::PauseFlagCallback
{
public:
    s32* unk0; // 0
};

// 0x50 bytes, as far as is known
class sead::MethodTreeNode : public sead::IDisposer
{
public:
    MethodTreeNode(sead::CriticalSection* criticalSection); // 0028B810
    ~MethodTreeNode(); // 002DDAB4
    void detachAll(); // 00223A18
    void call(); // 00221ADC
    void callRec(); // 002228D4
    void pushBackChild(sead::MethodTreeNode* child); // 00223AA0
    void unlock(); // 0028CBD0
    void lock(); // 0028CBE4
    void pushFrontChild(sead::MethodTreeNode* child); // 00222C3C
    static void attachCriticalSectionRec_(sead::MethodTreeNode* node, sead::CriticalSection* criticalSection); // 0022292C

    sead::TreeNode mTreeNode; // 10
    sead::MethodTreeNode* mTreeData; // 20
    sead::SafeString mName; // 24
    sead::MethodTreeNodeDelegate mDelegate; // 2C
    sead::CriticalSection* mCriticalSection; // 3C
    u8 unk40[0x4];
    s32 mPauseFlag; // 44
    sead::PauseFlagCallback* mPauseFlagCallback; // 48
    s32 unk4C; // 4C
};
