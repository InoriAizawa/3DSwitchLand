#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class KickKouraNrvAppear;
class KickKouraNrvBlow;
class KickKouraNrvMove;
class KickKouraNrvWait;
struct S_001E28D0;
struct S_001E28D0_28;
struct S_001E28D0_28_0;
struct S_001E34A4;
struct S_001E34A4_28;
struct S_001E34A4_28_0;
struct S_001E7234;
struct S_001E7234_28;
struct S_001E7234_28_0;
struct S_0031CD20_0;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x2c bytes, as far as is known
struct S_001E28D0
{
    u8 unk0[0x28];
    S_001E28D0_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001E28D0_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x2c bytes, as far as is known
struct S_001E34A4
{
    u8 unk0[0x28];
    S_001E34A4_28* unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_001E34A4_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x38 bytes, as far as is known
struct S_001E7234_28_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x8 bytes, as far as is known
struct S_0031CD20_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001E28D0_28
{
    S_001E28D0_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E34A4_28
{
    S_001E34A4_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E7234_28
{
    S_001E7234_28_0* unk0; // 0
};

// 0x2c bytes, as far as is known
struct S_001E7234
{
    u8 unk0[0x28];
    S_001E7234_28* unk28; // 28
};

namespace al { f32 calcSpeedH(al::LiveActor* actor); } // 001BCF10
namespace al { bool sendMsgKickKouraAttack(al::HitSensor* receiver, al::HitSensor* sender); } // 001E28D0
namespace al { s32 sendMsgKickKouraReflect(al::HitSensor* a1, al::HitSensor* a2); } // 001E34A4
namespace al { void sendMsg34(al::HitSensor* a1, al::HitSensor* a2); } // 001E7234
namespace rp { void appearOneUpPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 0021E1D0
namespace al { bool isOutOfClippingFrustum(al::LiveActor* actor, f32 radius, f32 farDistance); } // 00331424

extern KickKouraNrvWait sKickKouraNrvWait;
extern KickKouraNrvAppear sKickKouraNrvAppear;
extern KickKouraNrvMove sKickKouraNrvMove;
extern KickKouraNrvBlow sKickKouraNrvBlow;
