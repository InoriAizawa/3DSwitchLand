#pragma once

#include "Types.hpp"

namespace nn { namespace err { class FatalErrorInfo; } }

// What the system's error screen is told about a fatal error.
// 0x10 bytes, as far as is known
class nn::err::FatalErrorInfo
{
public:
    u8 mType; // 0
    u8 mRevisionHigh; // 1
    u16 mRevisionLow; // 2
    s32 mResult; // 4
    u32 mAddress; // 8
    u32 mProcessId; // C
};
