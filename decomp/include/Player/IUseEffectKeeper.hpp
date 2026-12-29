#pragma once

#include "Types.hpp"

class PlayerBoomerangNrvBrake;
class PlayerBoomerangNrvBrakeAbovePlayer;
class PlayerBoomerangNrvBreak;
class PlayerBoomerangNrvBurn;
class PlayerBoomerangNrvLoseSight;
class PlayerBoomerangNrvLoseSightAbovePlayer;
class PlayerBoomerangNrvReturn;
class PlayerBoomerangNrvReturnAbovePlayer;
class PlayerBoomerangNrvSpin;
class PlayerBoomerangNrvStop;
class PlayerBoomerangNrvStopAbovePlayer;
class PlayerBoomerangNrvWait;
struct S_00160E6C_28;
struct S_00160E6C_28_0;
struct S_00161A08;
struct S_00161A08_0;
struct S_001E7250;
struct S_001E7250_28;
struct S_001E7250_28_0;
namespace al { class EffectKeeper; }
namespace al { class HitSensor; }
namespace al { class IUseEffectKeeper; }

// 0x8c bytes, as far as is known
struct S_00161A08
{
    S_00161A08_0* unk0; // 0
    u8 unk4[0x80];
    s32 unk84; // 84
    s32 unk88; // 88
};

// 0x18 bytes, as far as is known
struct S_00161A08_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x2c bytes, as far as is known
struct S_001E7250
{
    u8 unk0[0x28];
    S_001E7250_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001E7250_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_00160E6C_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_001E7250_28
{
    S_001E7250_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00160E6C_28
{
    S_00160E6C_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
class al::IUseEffectKeeper
{
public:
    virtual al::EffectKeeper* getEffectKeeper() = 0; // v00

};

namespace rp { void breakPlayerBoomerang(); } // 00161ADC
namespace al { void endEffectClipped(al::IUseEffectKeeper* user); } // 001BFA84
namespace al { s32 sendMsgPlayerBoomerangAttack(al::HitSensor* a1, al::HitSensor* a2); } // 001E6688
namespace al { s32 sendMsgPlayerBoomerangReflect(al::HitSensor* a1, al::HitSensor* a2); } // 001E7250
namespace al { void startEffectClipped(al::IUseEffectKeeper* user); } // 0024ADAC

extern PlayerBoomerangNrvWait sPlayerBoomerangNrvWait;
extern PlayerBoomerangNrvSpin sPlayerBoomerangNrvSpin;
extern PlayerBoomerangNrvBrake sPlayerBoomerangNrvBrake;
extern PlayerBoomerangNrvStop sPlayerBoomerangNrvStop;
extern PlayerBoomerangNrvReturn sPlayerBoomerangNrvReturn;
extern PlayerBoomerangNrvLoseSight sPlayerBoomerangNrvLoseSight;
extern PlayerBoomerangNrvBrakeAbovePlayer sPlayerBoomerangNrvBrakeAbovePlayer;
extern PlayerBoomerangNrvStopAbovePlayer sPlayerBoomerangNrvStopAbovePlayer;
extern PlayerBoomerangNrvReturnAbovePlayer sPlayerBoomerangNrvReturnAbovePlayer;
extern PlayerBoomerangNrvLoseSightAbovePlayer sPlayerBoomerangNrvLoseSightAbovePlayer;
extern PlayerBoomerangNrvBurn sPlayerBoomerangNrvBurn;
extern PlayerBoomerangNrvBreak sPlayerBoomerangNrvBreak;
