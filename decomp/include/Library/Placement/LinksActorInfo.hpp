#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0027AB5C;
struct S_0027AB5C_;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_0027AB5C_
{
    sead::SafeString* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0027AB5C
{
    u8 unk0[0x4];
};

namespace al { const char* getLinksActorObjectName(const al::ActorInitInfo& info, s32 index); } // 0027AAE4
namespace al { s32 calcLinkChildNum(const al::ActorInitInfo& info); } // 0027AB5C
