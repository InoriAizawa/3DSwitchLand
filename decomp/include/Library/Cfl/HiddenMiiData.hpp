#pragma once

#include "Library/Cfl/MiiDataCore.hpp"
#include "Types.hpp"

namespace cfl { class HiddenMiiData; }

// 0x54 bytes, as far as is known
class cfl::HiddenMiiData : public cfl::MiiDataCore
{
public:
    u32 mTime; // 48
    u8 unk4C[0x8];
};
