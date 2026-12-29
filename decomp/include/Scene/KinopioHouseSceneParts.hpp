#pragma once

#include "Types.hpp"

class KinopioHouseSceneNrvFirstPresentMessage;
class KinopioHouseSceneNrvWait;
struct S_0017EB4C;
struct S_0017EB4C_64;
struct S_0017EB4C_64_0;
struct S_0017ECFC_3C;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

// 0x6c bytes, as far as is known
struct S_0017EB4C
{
    u8 unk0[0x64];
    S_0017EB4C_64* unk64; // 64
    s32 unk68; // 68
};

// 0x4 bytes, as far as is known
struct S_0017EB4C_64
{
    S_0017EB4C_64_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0017EB4C_64_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0017ECFC_3C
{
    s32* unk0; // 0
};

namespace rp { void registerItemSuperLeaf(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); } // 002CCB40
namespace rp { void killCounterWorld(); } // 002CCC68
namespace rp { void registerItemFireFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); } // 002CD0A4
namespace rp { void registerItemKinokoSuper(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); } // 002CD364
namespace rp { void useGuideView3D(); } // 002CE89C
namespace rp { void killCounterCoin(); } // 002CE930
namespace rp { void registerItemBoomerangFlower(al::LiveActor* actor, const char* actorName, const al::ActorInitInfo& info); } // 002CEBD8
namespace rp { void killCounterCollectCoin(); } // 002CED24

extern KinopioHouseSceneNrvFirstPresentMessage sKinopioHouseSceneNrvFirstPresentMessage;
extern KinopioHouseSceneNrvWait sKinopioHouseSceneNrvWait;
