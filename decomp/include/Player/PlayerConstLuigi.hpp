#pragma once

#include "Player/PlayerConst.hpp"
#include "Types.hpp"

// Luigi's values: he can hold a jump longer than Mario and slides longer before he stops; everything else is PlayerConst's.
// 0x4 bytes, as far as is known
class PlayerConstLuigi : public PlayerConst
{
public:
    virtual f32 getDashSpeedMax(); // 00328BD4 v38
    virtual u32 getBrakeFrame(); // 00328BB4 v3C
    virtual u32 getDashBrakeFrame(); // 00328BE4 v40
    virtual f32 getJumpSpeedStand(); // 00328BC4 v70
    virtual f32 getJumpSpeedWalk(); // 00328BA4 v74
    virtual u32 getJumpHoldFrame(); // 00328BF4 v78
    virtual f32 getJumpSpeedDashAddRate(); // 00328C04 v94
    virtual s32 getBrakeStopFrame(); // 00328C14 v2C0

};

extern f32 data_003EFAEC;
extern f32 data_003EFF4C;
