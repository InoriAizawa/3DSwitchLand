#include "Player/PlayerActionConditionWearPropeller.hpp"

#include "Player/PlayerWearBox.hpp"
#include "Types.hpp"

bool PlayerActionConditionWearPropeller::isMet()
{
    s32 wearKind;
    PlayerWearBox* wearBox = mWearBox;
    wearKind = 0;
    return wearBox->isWearKind(wearKind);
}

PlayerActionConditionWearPropeller::PlayerActionConditionWearPropeller(PlayerWearBox* wearBox)
{
    mWearBox = wearBox;
}
