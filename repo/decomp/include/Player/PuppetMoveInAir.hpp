#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_0026A930_0;
struct S_0026A9E8_0;
struct S_0026AA80;
struct S_0026AA80_0;
struct S_0026AAD4_0;
namespace al { class CameraTicket; }
namespace al { class LiveActor; }

// 0x30 bytes, as far as is known
struct S_0026A9E8_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x30 bytes, as far as is known
struct S_0026A930_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_0026AA80
{
    S_0026AA80_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0026AA80_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
};

// 0x68 bytes, as far as is known
struct S_0026AAD4_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

namespace rp { void movePuppetInAir(PlayerBindPuppet* puppet); } // 0026A930
void multiplyQuat(sead::Quatf* out, sead::Quatf* a, sead::Quatf* b); // 0026A950
namespace al { void startCamera(al::CameraTicket* ticket); } // 0026A9B0
namespace al { bool isActiveCamera(al::CameraTicket* ticket); } // 0026A9CC
namespace rp { sead::Vector3f& getPuppetUp(PlayerBindPuppet* puppet); } // 0026A9E8
namespace al { void showModel(al::LiveActor* actor); } // 0026A9F4
namespace al { void endCamera(al::CameraTicket* ticket); } // 0026AA58
namespace rp { void startPuppetUpperPunchTimer(PlayerBindPuppet* puppet, s32 frameNum); } // 0026AA74
namespace rp { void setPuppetQuat(PlayerBindPuppet* puppet, const sead::Quatf& quat); } // 0026AA80
namespace rp { void sendPuppetMsg59(PlayerBindPuppet* puppet); } // 0026AAD4
namespace al { bool isMsg59(u32 msg); } // 0026AAE0
namespace rp { void stopTimeLimitCounter(); } // 0026AAF0
namespace al { bool isMsg54(u32 msg); } // 0026AB40
namespace al { bool normalizeOrDirZ(sead::Vector3f* vec); } // 0026AB50
