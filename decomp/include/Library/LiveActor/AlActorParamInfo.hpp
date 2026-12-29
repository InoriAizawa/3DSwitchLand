#pragma once

#include "Library/Action/ActorParamType.hpp"
#include "Types.hpp"

namespace al { class ActorParamInfo; }

// mValue is a number (S32 or F32) or where the al::ActorParamMove, Jump, Sight or Rebound lies.
// 0xc bytes, as far as is known
class al::ActorParamInfo
{
public:
    ActorParamInfo(); // 001C949C

    const char* mName; // 0
    ActorParamType mType; // 4
    s32 mValue; // 8
};
