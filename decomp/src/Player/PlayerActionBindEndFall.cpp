#include "Player/PlayerActionBindEndFall.hpp"

#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionSwimDive.hpp"

void PlayerActionBindEndFall::moveCollision()
{
    PlayerActionAir::moveCollision();
}

void PlayerActionBindEndFall::move()
{
    PlayerActionAir::move();
}

PlayerActionBindEndFall::PlayerActionBindEndFall(PlayerActionParts* parts, PlayerActionFlag_4* flag)
    : PlayerActionAir(parts, flag)
{

}
