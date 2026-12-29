#pragma once

#include "Library/Nn/CommandRequestType.hpp"
#include "Types.hpp"

namespace nngx { class CommandRequest; }

// One piece of work for the graphics chip; what mArgs holds depends on mType.
// 0x1c bytes, as far as is known
class nngx::CommandRequest
{
public:
    CommandRequestType mType; // 0
    u8 unk1[0x1];
    bool mStopsList; // 2
    u8 unk3[0x1];
    s32 mArgs[6]; // 4
};
