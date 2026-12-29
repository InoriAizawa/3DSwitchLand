#include "Player/PlayerActionConditionSquatJumpCharged.hpp"

#include "Player/PlayerActionSquat_4.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerActionConditionSquatJumpCharged::isMet()
{
    s32 isCharged;
    PlayerActionSquat_4* squat = mSquat;
    if (bits(squat->getJumpCharge()) == 0x3F800000) {
        isCharged = 1;
    } else {
        isCharged = 0;
    }
    return isCharged;
}

PlayerActionConditionSquatJumpCharged::PlayerActionConditionSquatJumpCharged(PlayerActionSquat_4* squat)
{
    mSquat = squat;
}
