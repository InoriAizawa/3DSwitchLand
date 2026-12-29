#pragma once

#include "Types.hpp"

class CourseMiniature;
class WipeHolder;

// 0x18c bytes, as far as is known
struct S_00183AB0_C
{
    u8 unk0[0x154];
    WipeHolder* unk154; // 154
    u8 unk158[0x30];
    CourseMiniature* unk188; // 188
};
