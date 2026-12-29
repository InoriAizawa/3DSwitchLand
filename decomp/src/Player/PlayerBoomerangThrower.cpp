#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Player/PlayerBoomerang.hpp"
#include "Player/PlayerBoomerangThrower.hpp"
#include "Player/PlayerProperty.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void PlayerBoomerangThrower::startThrow()
{
    mBoomerang->throwByHost(mPlayerModel);
}

PlayerBoomerangThrower::PlayerBoomerangThrower(al::LiveActor* playerModel, const al::ActorInitInfo& info, PlayerProperty* property)
{
    mBoomerang = NULL;
    mPlayerModel = playerModel;
    mProperty = property;
    PlayerBoomerang* p = new PlayerBoomerang();
    mBoomerang = p;
    vcall<void>(p, 0x4, (s32)&info);
}

bool PlayerBoomerangThrower::isThrowable()
{
    return al::isDead(mBoomerang);
}
