#pragma once

#include "Types.hpp"

class SamboHeadNrvBlowDown;
class SamboHeadNrvMoveRail;
class SamboHeadNrvStand;
class SamboHeadNrvSwitchWait;

// 0x14 bytes, as far as is known
struct S_00321CA4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

extern u8 data_003D5E5C[];
extern s32 sSamboBodyMoveInterval;
extern SamboHeadNrvSwitchWait sSamboHeadNrvSwitchWait;
extern SamboHeadNrvStand sSamboHeadNrvStand;
extern SamboHeadNrvMoveRail sSamboHeadNrvMoveRail;
extern SamboHeadNrvBlowDown sSamboHeadNrvBlowDown;
