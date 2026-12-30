#pragma once

#include "Player/PlayerParts.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerActionParts;

// Stands stiff for a moment after a fall from high up.
// 0x8 bytes, as far as is known
class PlayerActionLandStiffen : public PlayerAction
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionLandStiffen, PlayerAction);
    PlayerActionLandStiffen(PlayerActionParts* parts); // 001A73AC
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void moveCollision(); // 001A732C v0C
    virtual void move(); // 001A73A8 v10
    virtual void setup(); // 001A7340 v14
    virtual void end() {} // 0013DE44, v18

    PlayerActionParts* mParts; // 4
};
