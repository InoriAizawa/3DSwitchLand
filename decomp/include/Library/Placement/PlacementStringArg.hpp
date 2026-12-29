#pragma once

#include "System/SafeString.hpp"

struct S_00265170;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_00265170
{
    sead::SafeString* unk0; // 0
};

namespace al { bool tryGetStringArg(const char**arg, const al::ActorInitInfo& info, const char* key); } // 00265170
