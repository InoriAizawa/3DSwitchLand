#pragma once

#include "Library/Action/ActionAnimType.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0024404C_28;
struct S_0024404C_28_0;
struct S_002441B0;
struct S_002443A0_0;
struct S_00244870;
struct S_00244908_0;
struct S_00244908_20;
struct S_00244908_20_0;
struct S_0024492C_0;
namespace al { class AnimPlayerMat; }
namespace al { class AnimPlayerSimple; }
namespace al { class LiveActor; }
namespace al { class Resource; }
namespace al { class StreetPassSystem; }
namespace nn { namespace cec { class MessageBox; } }
namespace nn { namespace fnd { class IAllocator; } }
namespace sead { class AudioPlayer; }
namespace sead { class StrTreeMap; }
namespace sead { class StrTreeMapNode; }

// 0x24 bytes, as far as is known
struct S_00244908_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00244870
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0024404C_28
{
    S_0024404C_28_0* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_0024404C_28_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
    al::AnimPlayerMat* unk24; // 24
    al::AnimPlayerSimple* unk28; // 28
    al::AnimPlayerSimple* unk2C; // 2C
    al::AnimPlayerSimple* unk30; // 30
    al::AnimPlayerSimple* unk34; // 34
};

// 0x10 bytes, as far as is known
struct S_002443A0_0
{
    s32 unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_00244908_20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A map from strings to pointers: a red-black tree with room for a fixed number of nodes.
// 0x14 bytes, as far as is known
class sead::StrTreeMap
{
public:
    sead::StrTreeMapNode* findNode_(sead::StrTreeMapNode* node, const sead::SafeString& key); // 001072F0
    void** find(const sead::SafeString& key); // 0024D9A4
    sead::StrTreeMapNode* insert(sead::StrTreeMapNode* root, sead::StrTreeMapNode* node); // 0028E424
    void** find_0024492C(const sead::SafeString& key); // 0024492C
    void eraseNodeForClear_(sead::StrTreeMapNode* node); // 003994FC

    sead::StrTreeMapNode* mRoot; // 0
    sead::StrTreeMapNode* mFreeNodes; // 4
    void* mWork; // 8
    s32 mNodeNum; // C
    s32 mMaxNodeNum; // 10
};

// Keeps the game's StreetPass box; its settings come from a file.
// 0x34 bytes, as far as is known
class al::StreetPassSystem
{
public:
    StreetPassSystem(s32 uniqueId, const char* configPath); // 001DA7AC
    s32 deleteMessage(s32 index, s32 boxType); // 001DA570
    s32 readMessage(void* buffer, s32 size, s32 index, s32 boxType); // 001DA410
    s32 lock(); // 00243B4C
    void unlock(); // 00244890
    s32 getMessageNum(s32 boxType); // 0023F95C
    s32 writeMessage(void* message, s32 size, s32 isReplace); // 00244544
    s32 createMessageBox(); // 001DA5D4
    s32 checkMessageBox(); // 00334E8C

    nn::fnd::IAllocator* mAllocator; // 0
    al::Resource* mResource; // 4
    s32 mTitleId; // 8
    const char16* mBoxTitle; // C
    const char16* mMessageInfo; // 10
    s32 mMaxOutBoxMessageNum; // 14
    s32 mMaxInBoxMessageNum; // 18
    s32 mMaxMessageSize; // 1C
    u16 mVersion; // 20
    u8 unk22[0x2];
    void* mLargeIcon; // 24
    void* mSmallIcon; // 28
    u8* mMessageBuffer; // 2C
    nn::cec::MessageBox* mMessageBox; // 30
};

// 0x4 bytes, as far as is known
struct S_002441B0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00244908_20
{
    S_00244908_20_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0024492C_0
{
    u8 unk0[0x4];
    S_0024492C_0* unk4; // 4
    S_0024492C_0* unk8; // 8
    u8 unkC[0x4];
    sead::SafeString unk10; // 10
};

namespace al { f32 getActionFrameRate(al::LiveActor* actor); } // 00244028
namespace al { f32 getAnimFrameRate(al::LiveActor* actor, ActionAnimType animType); } // 0024404C
s32 swprintf(const char16* buffer, s32 size, const char16* format, ...); // 002441B0
namespace al { bool isPageBreakTag(u16* string); } // 00244354
namespace al { bool isMessageTagMark(u16 letter); } // 0024438C
namespace al { s32 getStringLength(const char16* string); } // 00244870
namespace al { sead::AudioPlayer* getAudioPlayer(); } // 002448F8
namespace al { const char* getMessageTagGroupName(s32 group); } // 00244A00
