#pragma once

#include "Types.hpp"

struct S_0032262C_D0;
class SamboBodyNrvBlowDown;
class SamboBodyNrvBlowDownByHead;
class SamboBodyNrvMove;
namespace al { class LiveActor; }

// 0x28 bytes, as far as is known
struct S_0032262C_D0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

namespace rp { void appearCountUpCoin(al::LiveActor* actor); } // 002CCDEC

extern SamboBodyNrvMove sSamboBodyNrvMove;
extern SamboBodyNrvBlowDown sSamboBodyNrvBlowDown;
extern SamboBodyNrvBlowDownByHead sSamboBodyNrvBlowDownByHead;
