#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_002CC970;
struct S_002CC970_0;
namespace al { class IUseAudioKeeper; }
namespace al { class Se; }
namespace al { class Triangle; }

// 0x4 bytes, as far as is known
struct S_002CC970
{
    S_002CC970_0* unk0; // 0
};

// 0x58 bytes, as far as is known
struct S_002CC970_0
{
    u8 unk0[0x54];
    s32 unk54; // 54
};

namespace al { s32 getWallCode(const al::Triangle& triangle); } // 002CC834
namespace rp { al::Se* startSeUnlessMute(al::IUseAudioKeeper* user, const sead::SafeString& name); } // 002CC8C4
namespace rp { bool isPuppetTouchWall(PlayerBindPuppet* puppet); } // 002CC8F4
namespace rp { bool isPuppetActionPlaying(PlayerBindPuppet* puppet, const sead::SafeString& actionName); } // 002CC970
