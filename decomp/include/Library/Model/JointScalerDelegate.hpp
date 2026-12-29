#pragma once

#include "Types.hpp"

namespace al { class JointScaler; }
namespace al { class JointScalerDelegate; }
namespace nw { namespace gfx { class CalculatedTransform; } }

// 0x10 bytes, as far as is known
class al::JointScalerDelegate
{
public:
    virtual bool invoke(nw::gfx::CalculatedTransform* transform, s32 jointIndex); // 00399330 v00

    al::JointScaler* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
