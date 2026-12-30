#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoCamera;
class DemoPlayer;
class DemoSceneObj;
class DemoSceneObjHolder;
class PhotoLayout;
struct S_0021353C_1C;
struct S_0021353C_1C_0;
struct S_0021353C_24;
struct S_0021353C_24_C;
struct S_002136D8;
struct S_002136D8_0;
namespace al { class ActorInitInfo; }
namespace al { class ByamlIter; }
namespace al { class LiveActor; }

// 0x18 bytes, as far as is known
struct S_0021353C_1C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_0021353C_24
{
    u8 unk0[0xc];
    S_0021353C_24_C* unkC; // C
};

// 0x14 bytes, as far as is known
struct S_002136D8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x48 bytes, as far as is known
class DemoSceneObjHolder
{
public:
    DemoSceneObjHolder(); // 00195320
    void init(const al::ByamlIter& iter, const al::ActorInitInfo& info, s32 playerFigure, al::LiveActor* playerModel, bool isUseModelHolder); // 00194C84
    void setPlayerFigure(s32 figure); // 002708A8
    void setTrans(const sead::Vector3f& trans); // 001952BC
    s32 getCameraFrameMax(s32 index); // 0032C8D4
    bool isCameraEnd(s32 index); // 00213F24
    al::LiveActor* getPlayerActor(); // 0032C8C0
    void startCut(s32 cut); // 00213ED4
    bool isExistPlayer(); // 002136F4
    bool isPlayerCutEnd(); // 002136D8
    bool isExistCamera(); // 002136C8
    void endCamera(); // 002136B4
    bool isPhotoEnableSkip(); // 0025BC20
    void appear(); // 002257C8
    void end(); // 0025BCB8

    sead::Matrix34f mBaseMtx; // 0
    DemoSceneObj** mActors; // 30
    DemoPlayer* mPlayer; // 34
    DemoCamera* mCamera; // 38
    PhotoLayout* mPhoto; // 3C
    s32 mActorNum; // 40
    s32 mPlayerFigure; // 44
};

// 0xc bytes, as far as is known
struct S_0021353C_1C
{
    S_0021353C_1C_0* unk0; // 0
    u8 unk4[0x4];
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x10 bytes, as far as is known
struct S_0021353C_24_C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002136D8
{
    S_002136D8_0* unk0; // 0
};
