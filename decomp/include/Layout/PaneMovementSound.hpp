#pragma once

#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

class EnemyStateBlowDown;
class PaneMovementSound;
struct S_00278C64;
struct S_002790C0;
namespace al { class ByamlIter; }
namespace al { class IUseAudioKeeper; }
namespace al { class LayoutActor; }
namespace al { class LiveActor; }

// 0x1c bytes, as far as is known
struct S_002790C0
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    sead::Vector3f unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_00278C64
{
    f32 unk0; // 0
    f32 unk4; // 4
};

namespace al { bool tryGetByamlV2f(sead::Vector2f* vec, const al::ByamlIter& iter, const char* key); } // 00278C64
namespace al { bool isExistPane(al::LayoutActor* actor, const char* paneName); } // 00278F10
namespace rp { bool tryStartPaneMovementSound(al::IUseAudioKeeper* user, PaneMovementSound* sound, f32 value); } // 00278F3C
namespace al { bool normalizeOrZero(sead::Vector2f* vec); } // 002790C0
namespace al { f32 getRandom(f32 min, f32 max); } // 0027910C
namespace rp { void appearCoinByBlowDown(al::LiveActor* actor, EnemyStateBlowDown* state); } // 00279150

extern u8 data_003A274C[];
extern u8 data_003A2750[];
