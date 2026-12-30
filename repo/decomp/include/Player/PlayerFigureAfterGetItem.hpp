#pragma once

#include "Player/PlayerFigure.hpp"
#include "Types.hpp"

struct S_0036BC3C;
struct S_0036BC3C_;
struct S_0036BC3C__;

// 0x4 bytes, as far as is known
struct S_0036BC3C_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0036BC3C__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0036BC3C
{
    s32 unk0; // 0
};

namespace rp { void calcFigureAfterGetItem(PlayerFigure* outFigure, s32 self, const PlayerFigure& itemFigure, const PlayerFigure& figure); } // 0036BC3C

extern PlayerFigure sFigureAfterGetItem[49];
