#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_00125770_3C;
struct S_00125770_3C_0;
class TitleSceneNrvDemoEndClose;
namespace al { class BgmTrackState; }
namespace al { class NerveKeeper; }

// 0xc bytes, as far as is known
struct S_00125770_3C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00125770_3C
{
    S_00125770_3C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
class TitleSceneNrvDemoEndClose : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00354194 v00

};

namespace al { void startStageBgm(const char* name); } // 001D5B38
namespace al { void changeStageBgmTracks(const al::BgmTrackState& state, s32 step); } // 001D5B78
