#include "Library/Area/AreaObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitKill.hpp"
#include "MapObj/TransparentWallTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

void TransparentWall::makeActorDead()
{
    al::LiveActor::makeActorDead();
}

void TransparentWall::init(const al::ActorInitInfo& info)
{
    if (!al::isObjectName(info, "TransparentWallMoveLimit")) {
        al::initActor(this, info);
    } else {
        al::initActorWithArchiveName(this, info, "TransparentWall", "MoveLimit");
    }
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
    al::initStageSwitchKill(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchKill(this);
}

TransparentWall::TransparentWall(const sead::SafeString& name)
    : al::MapObjActor(name)
{

}
