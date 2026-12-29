#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class PlayerHandControlJoint;
struct S_001DB2A8;
namespace al { class LiveActor; }

// 0xc bytes, as far as is known
struct S_001DB2A8
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// A joint of the player's model whose place tells the shape of a hand: x for the left one, y for the right one.
// 0x10 bytes
class PlayerHandControlJoint
{
public:
    PlayerHandControlJoint(al::LiveActor* model, const char* jointName, s32 side); // 001A8370
    virtual f32 getFrame(); // 0032E428 v00

    al::LiveActor* mModel; // 4
    const char* mJointName; // 8
    s32 mSide; // C
};

namespace al { void calcJointLocalTrans(sead::Vector3f* trans, al::LiveActor* actor, const char* jointName); } // 001DB2A8
