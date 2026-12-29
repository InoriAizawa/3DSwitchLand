#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPropellerFlownFlag.hpp"

void PlayerPropellerFlownFlag::update()
{
    if (mIsFlown) {
        PlayerAction* currentAction = mActionGraph->getCurrentAction();
        if (!sead::IsDerivedFrom<PlayerActionPropeller>(currentAction)) mIsFlown = false;
    }
}
