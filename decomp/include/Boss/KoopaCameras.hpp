#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class Koopa;
class KoopaCameras;
class KoopaParts;
class KoopaSequence;
class KoopaSwitchNrvEnd;
class PlayerBindPuppet;
struct S_00141D38_68;
struct S_00141DF8_68;
struct S_00141DF8_68_14;
struct S_00141DF8_68_18;
struct S_00141EC8_68;
struct S_00141F00;
struct S_00141F00_0;
struct S_0015ED1C_8;
struct S_0015ED1C_8_0;
struct S_0015ED1C_8_8;
struct S_0015ED1C_8_C;
struct S_0016E1AC;
struct S_0016E1AC_0;
struct S_0016E1AC_10;
struct S_0016E1AC_14;
struct S_0016E1AC_4;
struct S_0016E1AC_8;
struct S_0016E1AC_C;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class IUseStageSwitch; }
namespace al { class MapObjActor; }

// 0x10 bytes, as far as is known
struct S_00141D38_68
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x24 bytes, as far as is known
struct S_00141EC8_68
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x14 bytes, as far as is known
struct S_0015ED1C_8
{
    S_0015ED1C_8_0* unk0; // 0
    s32 unk4; // 4
    S_0015ED1C_8_8* unk8; // 8
    S_0015ED1C_8_C* unkC; // C
    S_0015ED1C_8_C* unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0015ED1C_8_C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0015ED1C_8_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0015ED1C_8_0
{
    u8 unk0[0x4];
};

// 0x48 bytes, as far as is known
struct S_0016E1AC
{
    S_0016E1AC_0* unk0; // 0
    S_0016E1AC_4* unk4; // 4
    S_0016E1AC_8* unk8; // 8
    S_0016E1AC_C* unkC; // C
    S_0016E1AC_10* unk10; // 10
    sead::SafeString unk14; // 14
    u8 unk1C[0x10];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
    u8 unk30; // 30
    u8 unk31[0xf];
    sead::SafeString unk40; // 40
};

// 0x28 bytes, as far as is known
struct S_00141F00_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0xc bytes, as far as is known
struct S_00141F00
{
    S_00141F00_0* unk0; // 0
    u8 unk4[0x4];
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x4 bytes, as far as is known
struct S_0016E1AC_0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0016E1AC_4
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_00141DF8_68
{
    u8 unk0[0x14];
    S_00141DF8_68_14* unk14; // 14
    S_00141DF8_68_18* unk18; // 18
};

// 0x18 bytes, as far as is known
struct S_00141DF8_68_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_00141DF8_68_18
{
    u8 unk0[0x10];
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_0016E1AC_C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0016E1AC_10
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0016E1AC_8
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0016E1AC_14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x14 bytes, as far as is known
class KoopaCameras
{
public:
    KoopaCameras(al::MapObjActor* koopa, const al::ActorInitInfo& info, bool isLast); // 0017F910

    al::CameraTicket* mBattleCamera; // 0
    al::CameraTicket* mDashCamera; // 4
    al::CameraTicket* mBattleEndCamera; // 8
    al::CameraTicket* mLastDemoCamera; // C
    al::CameraTicket* mRoarCamera; // 10
};

namespace rp { const char* getKoopaArchiveName(const char* koopaName); } // 00141CE4
namespace rp { const char* getKoopaName(const al::ActorInitInfo& info); } // 00141D44
namespace rp { KoopaSequence* createKoopaSequence(const char* koopaName, Koopa* koopa, const al::ActorInitInfo& info); } // 00141F00
namespace rp { KoopaParts* createKoopaParts(const char* koopaName, al::MapObjActor* koopa, const al::ActorInitInfo& info); } // 00142350
namespace rp { KoopaCameras* createKoopaCameras(const char* koopaName, al::MapObjActor* koopa, const al::ActorInitInfo& info); } // 0014257C
namespace rp { bool endBindAndPuppetNull(PlayerBindPuppet** puppet); } // 0026F9A8
namespace al { void tryOnStageSwitchB(al::IUseStageSwitch* user); } // 0026F9E4

extern KoopaSwitchNrvEnd sKoopaSwitchNrvEnd;
