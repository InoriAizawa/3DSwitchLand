#pragma once

#include "Types.hpp"

struct S_001E611C;
struct S_002BB8C4_10;
struct S_C_003D5FA4_0;
namespace al { class AudioSystemBase; }
namespace al { class SeadAudioPlayer; }
namespace sead { class Audio3DListenerParam; }

// 0x4 bytes, as far as is known
struct S_001E611C
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
class sead::Audio3DListenerParam
{
public:
    f32 mInteriorSize; // 0
    f32 mMaxVolumeDistance; // 4
    f32 mUnitDistance; // 8
    s32 unkC; // C
    f32 mUnitBiquadFilterValue; // 10
    f32 mMaxBiquadFilterValue; // 14
};

// 0x30 bytes, as far as is known
struct S_C_003D5FA4_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x60 bytes, as far as is known
struct S_002BB8C4_10
{
    u8 unk0[0x48];
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    s32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
};

// 0x14 bytes, as far as is known
class al::AudioSystemBase
{
public:
    AudioSystemBase(); // 001BD1A4
    virtual void initPlayer(s32 a1); // 001BD118 v00
    virtual void init(); // 001CC520 v04
    virtual void finalize(); // 001BD18C v08
    virtual void update(); // 001BD1A0 v0C
    virtual void stopAll(s32 fadeFrames); // 001BD110 v10

    al::SeadAudioPlayer* mAudioPlayer; // 4
    void* mModules[3]; // 8
};

void func_001E611C(S_001E611C* a0); // 001E611C
namespace nn { namespace snd { void setClippingMode(s32 mode); } } // 001F7850
namespace nn { namespace snd { void setSurroundDepth(f32 depth); } } // 001F79D4
namespace nn { namespace snd { void setSpeakerPosition(s32 position); } } // 001F8078
