#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GyroInput;
class PlayerBindPuppet;
struct S_002CE958;
struct S_002CE958_0;
struct S_C_003D569C_68;
struct S_C_003D569C_68_0;
struct S_C_003D569C_6C;
struct S_C_003D569C_6C_0;
struct S_C_003D569C_74;
struct S_C_003D569C_78;
struct S_C_003D569C_78_0;
struct S_C_003D569C_78_0_0;
struct S_C_003D569C_98;
struct S_C_003D569C_98_0;
class Telescope;
class TelescopeNrvLook;
class TelescopeNrvLookEnd;
class TelescopeNrvLookStart;
class TelescopeNrvStepOff;
class TelescopeNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class CameraParamVision; }
namespace al { class CameraTicket; }
namespace al { class CollisionObj; }
namespace al { class HitSensor; }
namespace al { class LiveActor; }
namespace al { class SimpleLayoutAppearWait; }

// 0x4 bytes, as far as is known
struct S_002CE958
{
    S_002CE958_0* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_002CE958_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x14 bytes, as far as is known
struct S_C_003D569C_74
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_003D569C_78
{
    S_C_003D569C_78_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_C_003D569C_78_0_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_C_003D569C_68_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_003D569C_6C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x1c bytes, as far as is known
struct S_C_003D569C_98_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x64 bytes, as far as is known
struct S_C_003D569C_78_0
{
    S_C_003D569C_78_0_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x50];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_C_003D569C_68
{
    S_C_003D569C_68_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D569C_6C
{
    S_C_003D569C_6C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003D569C_98
{
    S_C_003D569C_98_0* unk0; // 0
};

// The binoculars the player looks through. While looking, the gyro and the stick turn the view, L and R zoom, and the linked targets appear.
// 0xa0 bytes
class Telescope : public al::MapObjActor
{
public:
    Telescope(const sead::SafeString& name); // 00324FEC
    virtual void init(const al::ActorInitInfo& info); // 00324AA4 v04
    virtual void makeActorAppeared(); // 00324634 v10
    virtual void makeActorDead(); // 00324614 v18
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00323FC0 v34
    void endLook(); // 00324DCC
    void startLook(); // 00324324
    void updateCamera(const sead::Vector3f& dir, f32 rate); // 0032447C
    void updateLook(); // 00324654

    PlayerBindPuppet* mPuppet; // 60
    GyroInput* mGyroInput; // 64
    al::SimpleLayoutAppearWait* mScopeLayout; // 68
    al::SimpleLayoutAppearWait* mGuideLayout; // 6C
    al::CameraTicket* mCameraTicket; // 70
    al::CameraParamVision* mVisionParam; // 74
    al::LiveActor** mTargets; // 78
    s32 mTargetNum; // 7C
    f32 mFovyMin; // 80
    f32 mFovyMax; // 84
    f32 mYawMax; // 88
    sead::Vector3f mPrevDir; // 8C
    al::CollisionObj* mCollisionObj; // 98
    const char* mPrevSoundListenerPoser; // 9C
};

namespace rp { void setPuppetInputInvalidFrame(PlayerBindPuppet* puppet, s32 frame); } // 002CE958
namespace rp { al::CameraTicket* initObjectProgramableCamera(al::LiveActor* actor, const al::ActorInitInfo& info, const char* name, s32 interpoleFrame); } // 002D1824

extern TelescopeNrvWait sTelescopeNrvWait;
extern TelescopeNrvLookStart sTelescopeNrvLookStart;
extern TelescopeNrvLook sTelescopeNrvLook;
extern TelescopeNrvLookEnd sTelescopeNrvLookEnd;
extern TelescopeNrvStepOff sTelescopeNrvStepOff;
