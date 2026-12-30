#include "Player/PlayerRollingMsgSender.hpp"

#include "Player/PlayerCollision.hpp"
#include "Player/PlayerCollisionMsgSender.hpp"
#include "Player/PlayerCollisionTrigger.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerRollingAttackChecker.hpp"
#include "Types.hpp"

bool PlayerRollingMsgSender::send(PlayerCollisionMsgSender* sender)
{
    PlayerTrigger* trigger;
    s32 v5;
    mIsAccepted9 = false;
    mIsAccepted8 = false;
    PlayerRollingAttackChecker* rollingChecker = mRollingChecker;
    s32 v = rollingChecker->vf00();
    if (v != 0) {
        if (sender->sendToWallParts(8)) mIsAccepted8 = true;
        if (sender->sendToWallParts(9)) mIsAccepted9 = true;
        if (mIsAccepted8) {
            trigger = mTrigger;
            v5 = 1;
        } else {
            if (!mIsAccepted9) goto L27;
            trigger = mTrigger;
            v5 = 0;
        }
        trigger->set((PlayerCollisionTrigger)v5);
        if (mIsAccepted8 || mIsAccepted9) {
            v = 1;
            return v;
        }
    L27:;
        v = 0;
    }
    return v;
}

PlayerRollingMsgSender::PlayerRollingMsgSender(PlayerRollingAttackChecker* rollingChecker, PlayerCollision* collision, PlayerTrigger* trigger)
{
    mIsAccepted8 = false;
    mIsAccepted9 = false;
    mRollingChecker = rollingChecker;
    mCollision = collision;
    mTrigger = trigger;
}
