#include "Player/PlayerUpperPunchCheckerUpdate.hpp"

#include "Player/PlayerActionAir.hpp"
#include "Player/PlayerActionJumpBroad.hpp"
#include "Player/PlayerActionJumpTurn.hpp"
#include "Player/PlayerActionRollingJump.hpp"
#include "Player/PlayerActionSwimJump.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerUpperPunchChecker.hpp"

void PlayerUpperPunchChecker::update(PlayerAction* action)
{
    mIsUpperPunch = false;
    if (!sead::IsDerivedFrom<PlayerActionAir>(action)) {
        if (!sead::IsDerivedFrom<PlayerActionJumpBroad>(action)) {
            if (!sead::IsDerivedFrom<PlayerActionJumpTurn>(action)) {
                if (!sead::IsDerivedFrom<PlayerActionRollingJump>(action)) {
                    if (!sead::IsDerivedFrom<PlayerActionSwimJump>(action)) return;
                }
            }
        }
    }
    mIsUpperPunch = true;
}
