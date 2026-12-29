#pragma once

#include "Library/Audio/BgmLine.hpp"
#include "Types.hpp"

namespace al { class BgmLineFanfare; }
namespace al { class BgmLineInfo; }
namespace al { class BgmPlayParamList; }

// 0x2c bytes
class al::BgmLineFanfare : public al::BgmLine
{
public:
    BgmLineFanfare(al::BgmLineInfo* info, al::BgmPlayParamList* playParamList); // 001BD48C

    s32 unk28; // 28
};
