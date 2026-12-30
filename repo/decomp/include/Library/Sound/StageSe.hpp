#pragma once

#include "Library/Sound/AudioEffect.hpp"
#include "Types.hpp"

struct S_001B6E6C_C;
struct S_001BB68C;
struct S_001BB68C_0;
struct S_001BB68C__0;
struct S_001E176C_4;
struct S_001E8D0C_4;
struct S_001EA5B0_18;
struct S_00251B48_0;
namespace al { class AreaObj; }
namespace al { class AudioEffectAreaChecker; }
namespace al { class BgmLinePlayer; }
namespace al { class SoundPlayerCtrl; }
namespace al { class SoundPlayerList; }
namespace al { class SoundVolumeControl; }
namespace al { class StageSe; }

// 0x1c bytes, as far as is known
struct S_001BB68C__0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x14 bytes, as far as is known
struct S_001BB68C
{
    S_001BB68C_0* unk0; // 0
    s32* unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_001E8D0C_4
{
    S_001E176C_4* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001EA5B0_18
{
    u8 unk0[0x8];
    al::BgmLinePlayer* unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_00251B48_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x8];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001B6E6C_C
{
    al::SoundPlayerCtrl* unk0; // 0
};

// 0x8 bytes, as far as is known
class al::AudioEffectAreaChecker
{
public:
    AudioEffectAreaChecker(); // 001E1E68
    bool isChanged(); // 001E1DC4
    s32 getAreaArg1(); // 001E1DD8
    s32 getAreaArg0(); // 001E1DF0

    al::AreaObj* mCurrentArea; // 0
    al::AreaObj* mPreviousArea; // 4
};

// 0x8 bytes, as far as is known
struct S_001BB68C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// How much echo a stage gives to its sounds; an area can change it and move the music to the side.
// 0x4c bytes
class al::StageSe : public al::AudioEffect
{
public:
    StageSe(); // 001B7068
    ~StageSe(); // 001B70F4
    virtual void update(); // 001B6F14 v10
    virtual void initStageSe(al::SoundPlayerList* playerList, const char* stageName); // 001B6E6C v14

    al::SoundVolumeControl* mVolumeControl; // 40
    al::SoundPlayerList* mPlayerList; // 44
    s32 mType; // 48
};

namespace al { void setStageBgmFromSide(bool isFromSide); } // 001D569C
namespace al { void setSeFxSend(al::SoundVolumeControl* sound, s32 index, f32 send); } // 00251B48
namespace al { al::SoundPlayerCtrl* findSoundPlayerCtrl(al::SoundPlayerList* playerList, s32 playerId); } // 00251BA8
