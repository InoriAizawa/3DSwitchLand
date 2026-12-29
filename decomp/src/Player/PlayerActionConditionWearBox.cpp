#include "Player/PlayerActionConditionWearBox.hpp"

#include "Player/PlayerWearBox.hpp"

bool PlayerActionConditionWearBox::isMet()
{
    PlayerWearBox* wearBox = mWearBox;
    return wearBox->isWear();
}

PlayerActionConditionWearBox::PlayerActionConditionWearBox(PlayerWearBox* wearBox)
{
    mWearBox = wearBox;
}
