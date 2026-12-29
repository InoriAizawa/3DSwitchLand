#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerBindPuppet;
struct S_00278698;
struct S_00278698_0;
namespace al { class HitSensor; }
namespace al { class LiveActor; }

// 0x4 bytes, as far as is known
struct S_00278698
{
    S_00278698_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_00278698_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

namespace rp { bool isMsgBindCancel(u32 msg); } // 00278604
namespace rp { void invalidateStageOperation(); } // 00278614
namespace rp { void calcPlayerFrontDir(sead::Vector3f* outDir); } // 0027863C
namespace al { void calcFrontDir(sead::Vector3f* frontDir, al::LiveActor* actor); } // 00278658
namespace rp { sead::Vector3f& getPuppetTrans(PlayerBindPuppet* puppet); } // 00278698
namespace rp { PlayerBindPuppet* startPlayerPuppet(al::HitSensor* self, al::HitSensor* other); } // 002786A4
namespace rp { bool isMsgBindInit(u32 msg); } // 002786DC
namespace rp { bool isPlayerOnGround(); } // 002786EC
namespace rp { bool isMsgBindStart(u32 msg); } // 00278708
namespace al { bool isMsgPlayerBoomerangBreak(u32 msg); } // 00278718
namespace al { bool isMsg41(u32 msg); } // 00278728
