#pragma once

#include "Types.hpp"

class PlayerAnimArchiveNames;
struct S_0015A99C_40;
struct S_00182638_0;

// 0x8 bytes, as far as is known
struct S_00182638_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0015A99C_40
{
    s32* unk0; // 0
};

namespace rp { PlayerAnimArchiveNames* getPlayerAnimArchiveNamesDemo(); } // 00152758
namespace rp { PlayerAnimArchiveNames* getPlayerAnimArchiveNamesKoopa(); } // 00152764
namespace rp { PlayerAnimArchiveNames* getPlayerAnimArchiveNamesKoopaLast(); } // 00152770

extern PlayerAnimArchiveNames sPlayerAnimArchiveNamesDemo;
extern PlayerAnimArchiveNames sPlayerAnimArchiveNamesKoopaLast;
