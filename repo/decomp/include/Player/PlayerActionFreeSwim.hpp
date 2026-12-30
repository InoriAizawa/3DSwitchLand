#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionFreeSwim;
class PlayerActionParts;
struct S_00258A4C;

// 0xc bytes, as far as is known
struct S_00258A4C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// Swimming in any direction: the stick turns the body, a paddle pushes the player along it. No other action leads here.
// 0xc bytes, as far as is known
class PlayerActionFreeSwim : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionFreeSwim, PlayerAction);
    PlayerActionFreeSwim(PlayerActionParts* parts); // 00174838
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 00173FBC v0C
    virtual void move(); // 0017401C v10
    virtual void setup(); // 00173FD0 v14
    virtual void end(); // 00174820 v18
    void turnVelocityToUp(); // 00173F44

    PlayerActionParts* mParts; // 4
    s32 mPaddleFrame; // 8
};

namespace rp { void rotateVec(sead::Vector3f* vec, const sead::Quatf& quat); } // 00258A4C
