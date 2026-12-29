#pragma once

#include "Library/Sead/TaskCtrStereoTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameSystem;
class RootTask;
struct S_C_003D4330_1AC;
struct S_C_003D4330_1AC_0;
struct S_C_003D4330_1AC_4;
struct S_C_003D4330_1B0;
struct S_C_003D4330_1B0_0;
class SoundSystem;
namespace sead { class AudioTask; }
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_C_003D4330_1B0
{
    S_C_003D4330_1B0_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_C_003D4330_1B0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_C_003D4330_1AC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_C_003D4330_1AC
{
    S_C_003D4330_1AC_0* unk0; // 0
    S_C_003D4330_1AC_4* unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_C_003D4330_1AC_4
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// The one task that the game has: it owns the sound and the GameSystem and passes calculating and drawing on to them.
// 0x1c0 bytes
class RootTask : public sead::TaskCtrStereo
{
public:
    RootTask(const sead::TaskConstructArg& arg); // 001037FC
    ~RootTask(); // 00318A14
    virtual void prepare(); // 0031889C v24
    virtual void calc(); // 003187B4 v54
    virtual void drawBottom(); // 00318848 v5C
    virtual void drawTopLeft(); // 00318864 v60
    virtual void drawTopRight(); // 00318880 v64

    SoundSystem* mSoundSystem; // 1AC
    GameSystem* mGameSystem; // 1B0
    sead::AudioTask* mAudioMgrTask; // 1B4
    sead::SafeString mSoundArchivePath; // 1B8
};

extern sead::AudioTask* sAudioTask;
