#pragma once

#include "Types.hpp"

struct S_00255DD4_68;

// 0x10 bytes, as far as is known
struct S_00255DD4_68
{
    u8 unk0[0xc];
    s32 unkC; // C
};

namespace rp { void restartTimeLimit(); } // 00255DE0
namespace rp { void quitThreadsAndCloseApplication(); } // 00255E70
namespace rp { bool showErrEula(const char* messageLabel); } // 00256178
