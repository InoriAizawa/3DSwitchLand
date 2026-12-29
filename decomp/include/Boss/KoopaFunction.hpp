#pragma once

#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

class Koopa;
struct S_00263CFC_68;
struct S_00263CFC_6C;
namespace al { class ActorInitInfo; }
namespace al { class IUseStageSwitch; }
namespace al { class LiveActor; }

// 0x14 bytes, as far as is known
struct S_00263CFC_68
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x2c bytes, as far as is known
struct S_00263CFC_6C
{
    u8 unk0[0x2c];
};

namespace rp { void turnToTargetDegree(al::LiveActor* actor, const sead::Vector3f& target, f32 degree); } // 0026399C
namespace rp { sead::Vector3f* calcDirToKoopaSwitch(sead::Vector3f* outDir, Koopa* koopa); } // 00263ABC
namespace al { s32 getRandom(s32 min, s32 max); } // 00263BB0
namespace rp { void calcKoopaFireDir(sead::Vector3f* dir, al::LiveActor* koopa, const sead::Vector3f& targetDir); } // 00263C04
namespace rp { sead::Vector3f* calcKoopaMouthPos(sead::Vector3f* outPos, al::LiveActor* koopa, f32 offsetX, f32 offsetY, f32 offsetZ); } // 00263C10
namespace al { bool tryNormalize(sead::Vector3f* outDir, const sead::Vector3f& vec); } // 00263CE0
namespace rp { void calcDashPathPos(sead::Vector3f* outPos, Koopa* koopa, const sead::Vector3f& pos); } // 00263CFC
namespace al { bool isNear(al::LiveActor* actor, const sead::Vector3f& position, f32 distance); } // 00264040
namespace al { void initStageSwitchWriteB(al::IUseStageSwitch* user, const al::ActorInitInfo& info); } // 002640A0
namespace al { void initStageSwitchWriteA(al::IUseStageSwitch* user, const al::ActorInitInfo& info); } // 002640F4
