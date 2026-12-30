#include "Player/PlayerActionBind.hpp"

#include "Player/PlayerAttack.hpp"
#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSensorTrigger.hpp"
#include "Player/PlayerWearBox.hpp"

void PlayerActionBind::moveCollision()
{

}

void PlayerActionBind::setup()
{
    mIsBindEnd = false;
    PlayerWearBox* wearBox = mWearBox;
    wearBox->disableWear();
}

void PlayerActionBind::move()
{
    if (mTrigger->isOn(cPlayerSensorTrigger_Damage) || mTrigger->isOn(cPlayerCollisionTrigger_DamageFloor)) {
        PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
        if (!damageInvalidTimer->isInvalid()) {
            IUsePlayerBind* bindable = mBindable;
            bindable->sendMsg59();
        }
    }
}

void PlayerActionBind::end()
{
    PlayerAttack* attack = mAttack;
    attack->invalidate();
    PlayerWearBox* wearBox = mWearBox;
    wearBox->enableWear();
}

PlayerActionBind::PlayerActionBind(IUsePlayerBind* bindable, PlayerTrigger* trigger, PlayerDamageInvalidTimer* damageInvalidTimer, PlayerAttack* attack, PlayerWearBox* wearBox)
{
    mIsBindEnd = false;
    mBindable = bindable;
    mTrigger = trigger;
    mDamageInvalidTimer = damageInvalidTimer;
    mAttack = attack;
    mWearBox = wearBox;
}
