#include "Player/PlayerPowerUpCheck.hpp"

#include "Item/ItemStockDirectorStock.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Player/PlayerBoomerangCheck.hpp"
#include "Player/PlayerFigureRaccoonDogAny.hpp"
#include "Player/PlayerFireCheck.hpp"
#include "Raw.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

bool rp::isPlayerPowerUp()
{
    bool isPowerUp;
    if (!rp::isPlayerFigureRaccoonDogOrSpecial() && !rp::isPlayerFire() && !rp::isPlayerBoomerang()) {
        isPowerUp = rp::isPlayerFigureRaccoonDogWhite();
        if (!isPowerUp) return isPowerUp;
    }
    isPowerUp = true;
    return isPowerUp;
}

bool rp::isPlayerDead()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    return vcall<bool>(stateInfo, 0x4);
}
