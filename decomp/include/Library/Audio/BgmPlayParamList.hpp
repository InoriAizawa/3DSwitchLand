#pragma once

#include "Types.hpp"

struct S_001D7E60_0;
struct S_001D8410_4;
namespace al { class BgmLinePlayer; }
namespace al { class BgmPauseCtrl; }
namespace al { class BgmPlayParam; }
namespace al { class BgmPlayParamList; }
namespace al { class BgmTrackCtrl; }
namespace al { class BgmTrackState; }
namespace nw { namespace snd { class SoundHandle; } }

// 0x10 bytes, as far as is known
class al::BgmTrackState
{
public:
    s32 mTracks[4]; // 0
};

// 0x30 bytes, as far as is known
struct S_001D7E60_0
{
    const char* unk0; // 0
    u8 unk4[0x2c];
};

// 0x2 bytes, as far as is known
struct S_001D8410_4
{
    u8 unk0; // 0
    u8 unk1; // 1
};

// 0x8 bytes, as far as is known
class al::BgmPlayParamList
{
public:
    BgmPlayParamList(); // 001D8384
    void init(); // 001D7EC4
    al::BgmPlayParam* find(const char* label); // 001D7E60

    al::BgmPlayParam* mParams; // 0
    s32 mParamNum; // 4
};

// Which tracks of a tune are heard: other ones when the player is under water or headphones are in use.
// 0x14 bytes, as far as is known
class al::BgmTrackCtrl
{
public:
    BgmTrackCtrl(nw::snd::SoundHandle* soundHandle); // 001D86C0
    void applyState(s32 fadeFrames); // 001D844C
    void update(bool isUseWaterSwap); // 001D851C
    void updateState(bool isUseWaterSwap); // 001D8638
    void setTrackMute(s32 trackIndex, bool isMute, s32 fadeFrames); // 00244C64

    s32 unk0; // 0
    al::BgmTrackState* mState; // 4
    al::BgmTrackState* mPrevState; // 8
    nw::snd::SoundHandle* mSoundHandle; // C
    bool mIsInWater; // 10
    bool mIsUseHeadPhone; // 11
    u8 unk12[0x2];
};

// Pauses and resumes a line's player, and keeps who asked for it.
// 0x8 bytes, as far as is known
class al::BgmPauseCtrl
{
public:
    BgmPauseCtrl(al::BgmLinePlayer* player); // 001D8410
    bool pause(s32 kind, s32 fadeFrames); // 001D8394
    bool resume(s32 kind, s32 fadeFrames); // 001D83D4

    al::BgmLinePlayer* mPlayer; // 0
    bool* mIsPauses; // 4
};
