#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindEndParam;
class PlayerBindPuppet;
struct S_C_003D43D8_64;
class WarpCube;
class WarpCubeNrvCoolDown;
class WarpCubeNrvIn;
class WarpCubeNrvOut;
class WarpCubeNrvOutSign;
class WarpCubeNrvWait;
class WarpCubeNrvWaitArrive;
namespace al { class ActorInitInfo; }
namespace al { class CameraTicket; }
namespace al { class HitSensor; }

// 0xa0 bytes, as far as is known
struct S_C_003D43D8_64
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
    s32 unk70; // 70
    s32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
    f32 unk84; // 84
    f32 unk88; // 88
    f32 unk8C; // 8C
    f32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    u8 unk9C; // 9C
    u8 unk9D; // 9D
    u8 unk9E[0x2];
};

// A box that takes the player to the other box it is linked to.
// 0xa0 bytes
class WarpCube : public al::MapObjActor
{
public:
    WarpCube(const sead::SafeString& name); // 003193F4
    virtual void init(const al::ActorInitInfo& info); // 00318DD4 v04
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 00318C58 v34
    void exeIn(); // 00319034

    PlayerBindPuppet* mPuppet; // 60
    WarpCube* mDestCube; // 64
    al::CameraTicket* mCamera; // 68
    sead::Vector3f mShadowSize; // 6C
    sead::Quatf mPuppetQuat; // 78
    sead::Vector3f mPuppetTrans; // 88
    s32 mCoolTime; // 94
    s32 mSeType; // 98
    bool mIsOpen; // 9C
    bool mIsOnce; // 9D
    u8 unk9E[0x2];
};

extern WarpCubeNrvWait sWarpCubeNrvWait;
extern WarpCubeNrvIn sWarpCubeNrvIn;
extern WarpCubeNrvOutSign sWarpCubeNrvOutSign;
extern WarpCubeNrvOut sWarpCubeNrvOut;
extern WarpCubeNrvCoolDown sWarpCubeNrvCoolDown;
extern WarpCubeNrvWaitArrive sWarpCubeNrvWaitArrive;
extern PlayerBindEndParam sWarpCubeBindEndParam;
