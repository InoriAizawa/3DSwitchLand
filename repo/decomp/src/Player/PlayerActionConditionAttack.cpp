#include "Player/PlayerActionConditionAttack.hpp"

#include "Player/PlayerAttack.hpp"

bool PlayerActionConditionAttack::isMet()
{
    PlayerAttack* attack = mAttack;
    return attack->isAttacking();
}

PlayerActionConditionAttack::PlayerActionConditionAttack(PlayerAttack* attack)
{
    mAttack = attack;
}
