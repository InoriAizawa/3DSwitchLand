#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class AnimInterpTable; }
namespace al { class AnimInterpTableDelegate; }

// 0x10 bytes, as far as is known
class al::AnimInterpTableDelegate
{
public:
    virtual bool invoke(sead::Matrix34f* transform, s32 jointIndex); // 003992D4 v00

    al::AnimInterpTable* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
