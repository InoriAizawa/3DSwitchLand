#pragma once

#include "Player/IPlayerPropellerFlownFlag.hpp"
#include "Player/PlayerPropellerFlownFlag_4.hpp"
#include "Types.hpp"

class PlayerActionGraph;

// Whether the propeller was used since the player last stood on the ground.
// 0x10 bytes
class PlayerPropellerFlownFlag : public IPlayerPropellerFlownFlag, public PlayerPropellerFlownFlag_4
{
public:
    PlayerPropellerFlownFlag(); // 001B4BF8
    virtual void setFlown(); // 001B4BEC v00
    virtual bool isFlown(); // 0032E750 v04
    virtual void update(); // v08

    PlayerActionGraph* mActionGraph; // 8
    bool mIsFlown; // C
    u8 unkD[0x3];
};
