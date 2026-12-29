#include "Player/PlayerStatueModel.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerParts.hpp"
#include "Types.hpp"

void PlayerStatueModel::appear()
{
    al::setTrans(this, al::getTrans(mPlayer));
    al::setRotate(this, al::getRotate(mPlayer));
    al::LiveActor::appear();
}

PlayerStatueModel::PlayerStatueModel(al::LiveActor* player, const al::ActorInitInfo& info, const char* archiveName)
    : al::LiveActor("\222\156\221\240" /* 地蔵 */)
{
    mPlayer = player;
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, archiveName, NULL);
    al::invalidateClipping(this);
    al::LiveActor::makeActorDead();
}

void PlayerStatueModel::control()
{
    al::setTrans(this, al::getTrans(mPlayer));
    al::setRotate(this, al::getRotate(mPlayer));
    al::setEffectInWater(&((al::IUseEffectKeeper&)*this), al::isInWater(al::getTrans(this)));
}
