#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CourseMiniature;
class GyroInput;
class GyroLauncherNrvAim;
class GyroLauncherNrvBindStart;
class GyroLauncherNrvLand;
class GyroLauncherNrvReady;
class GyroLauncherNrvWait;
class PlayerBindPuppet;
struct S_002CCBBC;
struct S_002CCBBC_0;
struct S_002CD0D0;
struct S_002CD0D0_0;
struct S_002CD794;
struct S_002CD794_;
struct S_002CD794__0;
struct S_002CEC04;
struct S_002CEC04_;
struct S_002CEC04__0;
namespace al { class CameraTicket; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_002CCBBC
{
    S_002CCBBC_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_002CCBBC_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_002CD0D0
{
    S_002CD0D0_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_002CD0D0_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_002CD794_
{
    S_002CD794__0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_002CD794__0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_002CD794
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_002CEC04_
{
    S_002CEC04__0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_002CEC04__0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_002CEC04
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

namespace rp { GyroInput* getGyroInput(); } // 0013A454
namespace al { f32 getSceneCameraFar(); } // 001C2D64
namespace al { f32 getSceneCameraNear(); } // 001C7F84
namespace al { void makeQuatRotationRate(sead::Quatf* quat, const sead::Vector3f& from, const sead::Vector3f& to, f32 rate); } // 001DE89C
namespace rp { bool isPuppetTouchAny(PlayerBindPuppet* puppet); } // 002CCBBC
namespace rp { bool isPuppetTouchCeiling(PlayerBindPuppet* puppet); } // 002CD0D0
namespace rp { void getPuppetWallNormal(sead::Vector3f* outNormal, PlayerBindPuppet* puppet); } // 002CD794
namespace rp { void useCannonScope(); } // 002CE874
namespace rp { void getPuppetCeilingNormal(sead::Vector3f* outNormal, PlayerBindPuppet* puppet); } // 002CEC04
namespace al { al::CameraTicket* initProgramableCamera(al::LiveActor* actor, const char* cameraName, s32 interpoleFrame); } // 002CF9C0

extern u8 data_003D6DF0[];
extern GyroLauncherNrvWait sGyroLauncherNrvWait;
extern GyroLauncherNrvBindStart sGyroLauncherNrvBindStart;
extern GyroLauncherNrvReady sGyroLauncherNrvReady;
extern GyroLauncherNrvAim sGyroLauncherNrvAim;
extern GyroLauncherNrvLand sGyroLauncherNrvLand;
extern CourseMiniature* data_0043050C;
