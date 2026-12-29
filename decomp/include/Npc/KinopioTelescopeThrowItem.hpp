#pragma once

#include "Types.hpp"

class KinopioTelescopeNrvTakeOutKinokoSuper;
class KinopioTelescopeNrvTakeOutOneUp;
struct S_0021328C_8;
struct S_0021328C_8_3C;

// 0x40 bytes, as far as is known
struct S_0021328C_8
{
    u8 unk0[0x3c];
    S_0021328C_8_3C* unk3C; // 3C
};

// 0x46 bytes, as far as is known
struct S_0021328C_8_3C
{
    u8 unk0[0x45];
    u8 unk45; // 45
};

extern KinopioTelescopeNrvTakeOutOneUp sKinopioTelescopeNrvTakeOutOneUp;
extern KinopioTelescopeNrvTakeOutKinokoSuper sKinopioTelescopeNrvTakeOutKinokoSuper;
