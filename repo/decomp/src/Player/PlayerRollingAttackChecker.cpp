#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActionJumpBroad.hpp"
#include "Player/PlayerActionRolling.hpp"
#include "Player/PlayerActionRollingJump.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerRollingAttackChecker.hpp"
#include "Types.hpp"

PlayerRollingAttackChecker::PlayerRollingAttackChecker(PlayerActionGraph* actionGraph)
{
    unk4 = (s32)actionGraph;
}

s32 PlayerRollingAttackChecker::vf00()
{
    PlayerAction* currentAction = ((PlayerActionGraph*)unk4)->getCurrentAction();
    if (!sead::IsDerivedFrom<PlayerActionRollingJump>(currentAction)) {
        PlayerAction* currentAction2 = ((PlayerActionGraph*)unk4)->getCurrentAction();
        if (!sead::IsDerivedFrom<PlayerActionRolling>(currentAction2)) {
            PlayerAction* currentAction3 = ((PlayerActionGraph*)unk4)->getCurrentAction();
            if (!sead::IsDerivedFrom<PlayerActionJumpBroad>(currentAction3)) return 0;
        }
    }
    return 1;
}
