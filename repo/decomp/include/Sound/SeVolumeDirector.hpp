#pragma once

#include "Library/Sound/SeDirector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_00199B64_8;
struct S_00199C9C_0;
struct S_00199C9C_24;
struct S_00199C9C_24_0;
struct S_00199C9C_24_0_0;
struct S_00199C9C_8;
class SeVolumeDirector;
class SeVolumeModifier;
class SeVolumeModifierHolder;
namespace al { class LinearInterpolator; }
namespace al { class SeEmitterHolder; }
namespace al { class SoundVolumeControl; }
namespace sead { class AudioPlayer; }

// 0x4 bytes, as far as is known
struct S_00199B64_8
{
    SeVolumeModifier* unk0; // 0
};

// Twelve volume controls, one per group of sounds, that move to the volumes of a preset.
// 0x28 bytes, as far as is known
class SeVolumeModifier
{
public:
    const char* changePreset(const char* presetName, s32 frameNum); // 00253620

    sead::PtrArray<al::SoundVolumeControl> mVolumeControls; // 0
    const char* mPresetName; // C
    const char* mPrevPresetName; // 10
    s32 mHoldFrame; // 14
    s32 mEndFrame; // 18
    sead::PtrArray<al::LinearInterpolator> mInterpolators; // 1C
};

// 0x4 bytes, as far as is known
struct S_00199C9C_24
{
    S_00199C9C_24_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00199C9C_24_0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00199C9C_8
{
    al::SeEmitterHolder* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00199C9C_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00199C9C_24_0
{
    S_00199C9C_24_0_0* unk0; // 0
};

// 0xc bytes, as far as is known
class SeVolumeModifierHolder
{
public:
    SeVolumeModifierHolder(); // 00199C9C
    void hold(s32 index, const char* presetName, s32 startFrames, s32 endFrames, s32 holdFrames); // 00199B64
    const char* changePreset(s32 index, const char* presetName, s32 frameNum); // 00253608

    sead::PtrArray<SeVolumeModifier> mModifiers; // 0
};

// Turns groups of sounds down for a while; how loud each group stays depends on the preset, such as a demo or the timer running out.
// 0x14 bytes
class SeVolumeDirector : public al::SeDirector
{
public:
    SeVolumeDirector(); // 001A2F08
    virtual void init(sead::AudioPlayer* audioPlayer, s32 exceptPlayerId); // 00199ABC v00
    virtual void update(); // 00199BC4 v04

    SeVolumeModifierHolder* mModifiers; // 10
};
