#include "Player/PlayerActionSquatEndSetup.hpp"

#include "Player/PlayerActionBrakeAnim.hpp"
#include "Player/PlayerActionSquatEnd.hpp"
#include "Player/PlayerActionSwimDive.hpp"
#include "Player/PlayerAttack.hpp"

void PlayerActionSquatEnd::setup()
{
    PlayerActionBrakeAnim::setup();
    PlayerAttack* attack = mParts->mAttack;
    attack->validate();
}

void PlayerActionSquatEnd::end()
{
    PlayerAttack* attack = mParts->mAttack;
    attack->invalidate();
}
