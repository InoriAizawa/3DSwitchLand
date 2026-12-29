#pragma once

#include "Player/PlayerActionFall.hpp"
#include "System/RuntimeTypeInfo.hpp"

class PlayerActionFlag_4;
class PlayerActionParts;
class PlayerWallTouchInfo;

// The fall after a slide along a wall; remembers the wall, so that a wall jump stays possible for a moment.
// 0x5c bytes, as far as is known
class PlayerActionWallSlideFall : public PlayerActionFall
{
public:
    SEAD_RTTI_OVERRIDE(PlayerActionWallSlideFall, PlayerActionFall);
    PlayerActionWallSlideFall(PlayerActionParts* parts, PlayerActionFlag_4* flag, PlayerWallTouchInfo* wallTouchInfo); // 00197C5C
    virtual void setup(); // 00197B9C v14
    virtual void end(); // 00197C40 v18

    PlayerWallTouchInfo* mWallTouchInfo; // 58
};
