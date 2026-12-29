#pragma once

#include "Layout/StaffRollLineKind.hpp"
#include "Types.hpp"

class StaffRollLineInfo;
class StaffRollShownLine;
namespace al { class LayoutActor; }

// What a line of the credits is and how many of each kind stand above it; that gives its height.
// 0x10 bytes, as far as is known
class StaffRollLineInfo
{
public:
    StaffRollLineInfo(); // 001A05AC

    StaffRollLineKind mKind; // 0
    s32 mPrevJobNum; // 4
    s32 mPrevNameNum; // 8
    s32 mPrevBlankNum; // C
};

// 0x8 bytes, as far as is known
class StaffRollShownLine
{
public:
    StaffRollShownLine(); // 001A059C

    al::LayoutActor* mLayout; // 0
    s32 mLine; // 4
};
