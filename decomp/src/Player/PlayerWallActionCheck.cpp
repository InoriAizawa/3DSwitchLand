#include "Player/PlayerWallActionCheck.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Player/PlayerActionGraphCurrent.hpp"
#include "Player/PlayerActionWallJump.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

bool rp::isPlayerWallSlide()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    return vcall<bool>(stateInfo, 0x28);
}

void rp::killPlayer()
{
    al::LiveActor* playerActor = getPlayerActor();
    ((PlayerDeadStarter*)field<s32>(field<s32>(playerActor, 0x74), 0x44))->start();
}

bool rp::isPlayerWallJump(s32 playerIndex)
{
    al::LiveActor* playerActor = getPlayerActor();
    PlayerAction* currentAction = ((PlayerActionGraph*)field<s32>(field<s32>(playerActor, 0x74), 0x48))->getCurrentAction();
    return sead::IsDerivedFrom<PlayerActionWallJump>(currentAction) ? 1 : 0;
}
