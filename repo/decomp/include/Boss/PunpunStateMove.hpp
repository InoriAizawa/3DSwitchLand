#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class PunpunBoomerang;
class PunpunMovePoint;
class PunpunStateMoveParam;
namespace al { class ActorInitInfo; }
namespace al { class ActorStateParabolicMove; }
namespace al { class LiveActor; }
namespace al { class MapObjActor; }

// Jumps from one place of the arena to another; the places are the objects linked to the boss.
// 0x30 bytes
class PunpunStateMove : public al::NerveStateBase
{
public:
    PunpunStateMove(al::MapObjActor* actor, const al::ActorInitInfo& info, PunpunBoomerang* boomerang); // 0025CEF4
    virtual void appear(); // 00166A9C v10
    virtual void kill(); // 00166A88 v14
    void initPoints(const al::ActorInitInfo& info); // 0016687C
    sead::Vector3f& decideNextPoint(); // 0016669C
    void exeJumpStart(); // 001665B0
    void enableAllPoints(); // 00166A5C

    al::LiveActor* mActor; // C
    PunpunStateMoveParam* mParam; // 10
    sead::PtrArrayImpl mPoints; // 14
    PunpunMovePoint** mCurrentPoint; // 20
    al::ActorStateParabolicMove* mParabola; // 24
    PunpunBoomerang* mBoomerang; // 28
    bool mIsRecoverShell; // 2C
    u8 unk2D[0x3];
};
