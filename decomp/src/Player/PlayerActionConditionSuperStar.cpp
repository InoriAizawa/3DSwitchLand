#include "Player/PlayerActionConditionSuperStar.hpp"

#include "Player/PlayerSuperStar.hpp"

bool PlayerActionConditionSuperStar::isMet()
{
    PlayerSuperStar* superStar = mSuperStar;
    return superStar->isActive();
}

PlayerActionConditionSuperStar::PlayerActionConditionSuperStar(PlayerSuperStar* superStar)
{
    mSuperStar = superStar;
}
