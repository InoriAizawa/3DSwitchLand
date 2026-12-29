#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "MapObj/WarpDoorChangeKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_C_003D4470_64;
class WarpDoor;
class WarpDoorNrvWait;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }

// 0xb0 bytes, as far as is known
struct S_C_003D4470_64
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x50];
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    s32 unk80; // 80
    s32 unk84; // 84
    s32 unk88; // 88
    s32 unk8C; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
    s32 unkA4; // A4
    s32 unkA8; // A8
    u8 unkAC; // AC
    u8 unkAD[0x3];
};

// A door that takes the player to the next one linked to it. The change doors turn the player into fire or raccoon form on the way.
// 0xb0 bytes
class WarpDoor : public al::MapObjActor
{
public:
    WarpDoor(const sead::SafeString& name); // 00319AD4
    virtual void init(const al::ActorInitInfo& info); // 003195E8 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00319474 v34
    virtual void control(); // 00319814 v4C

    PlayerBindPuppet* mPuppet; // 60
    WarpDoor* mExitDoor; // 64
    al::CameraTicket* mExitCamera; // 68
    al::HitSensor* mPlayerSensor; // 6C
    sead::Quatf mPuppetStartQuat; // 70
    sead::Vector3f mPuppetStartTrans; // 80
    sead::Vector3f mInitTrans; // 8C
    sead::Vector3f mFrontPos; // 98
    s32 mWallTouchFrame; // A4
    WarpDoorChangeKind mChangeKind; // A8
    bool mIsHiddenUntilUsed; // AC
    u8 unkAD[0x3];
};

namespace rp { void changePlayerFigureFireByDoor(al::HitSensor* playerSensor); } // 002CF7D0
namespace rp { void changePlayerFigureRaccoonDogByDoor(al::HitSensor* playerSensor); } // 002D0FE8

extern WarpDoorNrvWait sWarpDoorNrvWait;
