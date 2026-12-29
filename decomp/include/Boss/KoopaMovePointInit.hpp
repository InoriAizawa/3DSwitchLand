#pragma once

#include "Boss/KoopaAttackKind.hpp"
#include "Boss/KoopaMovePointKind.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class AreaObjGroup; }

// A place that Bowser can jump to; what he does there depends on the player being in its range.
// 0x78 bytes, as far as is known
class KoopaMovePoint : public al::MapObjActor
{
public:
    KoopaMovePoint(); // 0014CDF0
    virtual void init(const al::ActorInitInfo& info); // 0014CCD8 v04
    bool isInRange(const sead::Vector3f& pos); // 0014CDB8

    s32 mAreaId; // 60
    KoopaMovePointKind mKind; // 64
    KoopaAttackKind mAttackKind; // 68
    f32 mRange; // 6C
    bool mIsValid; // 70
    u8 unk71[0x3];
    al::AreaObjGroup* mAreaGroup; // 74
};
