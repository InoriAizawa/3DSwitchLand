#pragma once

#include "Library/Cfl/MiiDataCore.hpp"
#include "Types.hpp"

namespace cfl { class MiiDataOfficial; }

// 0x5c bytes, as far as is known
class cfl::MiiDataOfficial : public cfl::MiiDataCore
{
public:
    u16 mCreatorName[10]; // 48
};
