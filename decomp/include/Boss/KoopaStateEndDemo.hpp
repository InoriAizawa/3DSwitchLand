#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoStarter;
class Koopa;
class KoopaStateEndDemo;
class KoopaStateEndDemoNrvBlowDamage;
class KoopaStateEndDemoNrvDash;
class KoopaStateEndDemoNrvFlinchBack;
class KoopaStateEndDemoNrvSwitchOn;
class KoopaStateEndDemoNrvWaitDemoEnd;
class KoopaSwitch;
struct S_0014241C;
struct S_0014241C_64;
struct S_00142698;
struct S_00142698_64;
struct S_001426B0;
struct S_001426B0_68;
struct S_00142914;
struct S_00142914_68;
struct S_00142AF4;
struct S_00142AF4_64;
struct S_C_003CE1A0_10_0;
namespace al { class ActorInitInfo; }

// 0x68 bytes, as far as is known
struct S_0014241C
{
    u8 unk0[0x64];
    S_0014241C_64* unk64; // 64
};

// 0x10 bytes, as far as is known
struct S_0014241C_64
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x68 bytes, as far as is known
struct S_00142698
{
    u8 unk0[0x64];
    S_00142698_64* unk64; // 64
};

// 0x10 bytes, as far as is known
struct S_00142698_64
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x6c bytes, as far as is known
struct S_001426B0
{
    u8 unk0[0x68];
    S_001426B0_68* unk68; // 68
};

// 0x14 bytes, as far as is known
struct S_001426B0_68
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x6c bytes, as far as is known
struct S_00142914
{
    u8 unk0[0x68];
    S_00142914_68* unk68; // 68
};

// 0x14 bytes, as far as is known
struct S_00142914_68
{
    u8 unk0[0x10];
    KoopaSwitch* unk10; // 10
};

// 0x68 bytes, as far as is known
struct S_00142AF4
{
    u8 unk0[0x64];
    S_00142AF4_64* unk64; // 64
};

// 0x10 bytes, as far as is known
struct S_00142AF4_64
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_C_003CE1A0_10_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// The end of the last fight: Bowser is hit by the switch's blow, falls and burns while the demo's camera watches.
// 0x20 bytes
class KoopaStateEndDemo : public al::NerveStateBase
{
public:
    KoopaStateEndDemo(Koopa* koopa, const al::ActorInitInfo& info); // 00189BB0
    virtual void appear(); // 00189B5C v10
    virtual void kill(); // 00189B3C v14

    Koopa* mKoopa; // C
    DemoStarter* mDemoStarter; // 10
    sead::Vector3f mCameraTarget; // 14
};

namespace rp { void startCameraShakeStrong(); } // 001360E0

extern KoopaStateEndDemoNrvFlinchBack sKoopaStateEndDemoNrvFlinchBack;
extern KoopaStateEndDemoNrvDash sKoopaStateEndDemoNrvDash;
extern KoopaStateEndDemoNrvSwitchOn sKoopaStateEndDemoNrvSwitchOn;
extern KoopaStateEndDemoNrvBlowDamage sKoopaStateEndDemoNrvBlowDamage;
extern KoopaStateEndDemoNrvWaitDemoEnd sKoopaStateEndDemoNrvWaitDemoEnd;
