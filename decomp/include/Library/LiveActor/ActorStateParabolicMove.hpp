#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorStateParabolicMove; }
namespace al { class LiveActor; }
namespace al { class ParabolicPath; }

// Moves an actor along an arc to a point, as a jump.
// 0x28 bytes
class al::ActorStateParabolicMove : public al::NerveStateBase
{
public:
    ActorStateParabolicMove(al::LiveActor* actor, bool isUseVelocity); // 001E0A5C
    void start(const sead::Vector3f& targetPos, f32 height, f32 speed); // 001E0988
    bool isEnd(); // 0026855C
    bool isPassedTop(); // 0033594C

    al::LiveActor* mActor; // C
    al::ParabolicPath* mPath; // 10
    sead::Vector3f unk14; // 14
    s32 mMoveTime; // 20
    bool mIsUseVelocity; // 24
    u8 unk25[0x3];
};
