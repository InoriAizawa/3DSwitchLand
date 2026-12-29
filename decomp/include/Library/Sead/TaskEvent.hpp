#pragma once

#include "Types.hpp"

namespace sead { class TaskEvent; }

// 0x8 bytes, as far as is known
class sead::TaskEvent
{
public:
    u8 unk0[0x4];
    u8 mId; // 4
    u8 unk5[0x3];
};
