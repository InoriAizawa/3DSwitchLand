#pragma once

#include "Types.hpp"

class Koopa;
struct S_0014D248;
struct S_0025A590_68;
struct S_0025A5C4_68;
namespace al { class NerveStateBase; }

// 0x20 bytes, as far as is known
struct S_0025A590_68
{
    u8 unk0[0x1c];
    S_0014D248* unk1C; // 1C
};

// 0x20 bytes, as far as is known
struct S_0025A5C4_68
{
    u8 unk0[0x1c];
    S_0014D248* unk1C; // 1C
};

namespace rp { al::NerveStateBase* createKoopaStateTailAttack(Koopa* koopa); } // 0025A4C8
namespace rp { al::NerveStateBase* createKoopaStateTurnJump(Koopa* koopa); } // 0025A540
namespace rp { al::NerveStateBase* createKoopaStateJump(Koopa* koopa); } // 0025A568
namespace rp { al::NerveStateBase* createKoopaStateFireNear(Koopa* koopa); } // 0025A590
namespace rp { al::NerveStateBase* createKoopaStateFireLong(Koopa* koopa); } // 0025A5C4
namespace rp { al::NerveStateBase* createKoopaStateDemoBattleEnd(Koopa* koopa); } // 0025A5F8
namespace rp { al::NerveStateBase* createKoopaStateDemoBattleMiddle(Koopa* koopa); } // 0025A620
namespace rp { al::NerveStateBase* createKoopaStateDemoBattleStart(Koopa* koopa); } // 0025A648
