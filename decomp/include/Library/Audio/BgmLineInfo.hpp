#pragma once

#include "Types.hpp"

namespace al { class BgmLineInfo; }
namespace al { class BgmLineLabel; }

// 0x8 bytes, as far as is known
class al::BgmLineInfo
{
public:
    al::BgmLineLabel* mLabels; // 0
    s32 mLabelNum; // 4
};
