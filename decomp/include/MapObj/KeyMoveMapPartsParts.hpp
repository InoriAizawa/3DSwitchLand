#pragma once

#include "System/SafeString.hpp"

struct S_001CD78C;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_001CD78C
{
    sead::SafeString* unk0; // 0
};

namespace rp { bool isExistShapeModelNo(const al::ActorInitInfo& info); } // 001CD78C
