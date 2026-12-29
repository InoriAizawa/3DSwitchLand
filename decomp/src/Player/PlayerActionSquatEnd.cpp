#include "Player/PlayerActionSquatEnd.hpp"

#include "Player/PlayerActionBrakeAnim.hpp"
#include "Player/PlayerActionSwimDive.hpp"

PlayerActionSquatEnd::PlayerActionSquatEnd(PlayerActionParts* parts)
    : PlayerActionBrakeAnim(parts, "SquatEnd", 0.8f)
{

}
