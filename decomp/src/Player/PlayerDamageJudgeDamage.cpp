#include "Player/PlayerDamageJudgeDamage.hpp"

#include "Player/IUsePlayerDamage.hpp"
#include "Player/PlayerDamageKeeper.hpp"
#include "Player/PlayerWearBox.hpp"

// As update, but it does not ask whether the player can be hurt now.
void PlayerDamageJudge::damage()
{
    PlayerWearBox* wearBox = mWearBox;
    if (wearBox->isWear()) {
        IUsePlayerDamage* listener2 = mListener;
        if (listener2) listener2->onDamage();
        PlayerDamageKeeper* damageKeeper4 = mDamageKeeper;
        damageKeeper4->startInvalid();
        return;
    }
    PlayerDamageKeeper* damageKeeper = mDamageKeeper;
    damageKeeper->damage();
    PlayerDamageKeeper* damageKeeper2 = mDamageKeeper;
    damageKeeper2->startInvalid();
    if (!mListener) return;
    PlayerDamageKeeper* damageKeeper3 = mDamageKeeper;
    bool isLastDamage = damageKeeper3->isLastDamage();
    IUsePlayerDamage* listener = mListener;
    if (!isLastDamage) {
        listener->onDamage();
        return;
    }
    listener->onLastDamage();
}
