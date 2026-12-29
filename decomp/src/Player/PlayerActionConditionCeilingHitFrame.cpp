#include "Player/PlayerActionConditionCeilingHitFrame.hpp"

#include "Player/PlayerParts.hpp"
#include "Types.hpp"

bool PlayerActionConditionCeilingHitFrame::isMet()
{
    return (u32)mCeilingHitCounter->mFrame >= (u32)mFrame ? 1 : 0;
}

PlayerActionConditionCeilingHitFrame::PlayerActionConditionCeilingHitFrame(PlayerCeilingHitCounter* ceilingHitCounter, s32 frame)
{
    mCeilingHitCounter = ceilingHitCounter;
    mFrame = frame;
}
