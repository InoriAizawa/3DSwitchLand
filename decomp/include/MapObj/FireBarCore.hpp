#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FireBar;
class FireBarCore;
struct S_C_003C5F10_60;
struct S_C_003C5F10_60_0;
struct S_C_003C5F10_60_0_0;
namespace al { class ActorInitInfo; }

// 0x4 bytes, as far as is known
struct S_C_003C5F10_60
{
    S_C_003C5F10_60_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_C_003C5F10_60_0_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_C_003C5F10_60_0
{
    S_C_003C5F10_60_0_0* unk0; // 0
};

// 0x70 bytes
class FireBarCore : public al::MapObjActor
{
public:
    FireBarCore(const sead::SafeString& a1); // 0012C1D0
    virtual void init(const al::ActorInitInfo& info); // 0012BEC0 v04
    virtual void startClipped(); // 0012BE7C v28
    virtual void endClipped(); // 0012BE38 v2C
    virtual void control(); // 0012C108 v4C

    FireBar** mFireBars; // 60
    s32 mFireBarNum; // 64
    f32 mRotateSpeed; // 68
    f32 mAngle; // 6C
};
