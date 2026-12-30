#pragma once

#include "Library/Effect/EffectEmitEmitter.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001CC780_8;
struct S_001CC7B8;
struct S_001CC7B8_C;
namespace al { class EffectObjectInfo; }
namespace al { class ExecuteTableHolderDraw; }
namespace al { class ExecuteTableHolderUpdate; }

// 0x4 bytes, as far as is known
struct S_001CC7B8_C
{
    al::ExecuteTableHolderDraw* unk0; // 0
};

// 0x58 bytes, as far as is known
struct S_001CC780_8
{
    sead::SafeString unk0; // 0
    al::EffectInfo unk8; // 8
};

// 0xc bytes, as far as is known
class al::EffectObjectInfo
{
public:
    EffectObjectInfo(); // 001CC780

    const char* mObjectName; // 0
    s32 mEffectNum; // 4
    al::EffectInfo* mEffectInfos; // 8
};

// 0x10 bytes, as far as is known
struct S_001CC7B8
{
    u8 unk0[0x4];
    al::ExecuteTableHolderUpdate* unk4; // 4
    s32 unk8; // 8
    S_001CC7B8_C* unkC; // C
};

namespace al { void registerExecutorUser(void* user, const char* listName); } // 001CC794
