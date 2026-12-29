#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class RailMoveMovement; }

// mMoveType is 0, 1 or 2; 2 moves with al::moveSyncRail.
// 0x18 bytes
class al::RailMoveMovement : public al::NerveStateBase
{
public:
    RailMoveMovement(al::LiveActor* actor, const al::ActorInitInfo& info, const char* speedArgName, const char* moveTypeArgName); // 001D13E4

    al::LiveActor* mActor; // C
    f32 mSpeed; // 10
    s32 mMoveType; // 14
};
