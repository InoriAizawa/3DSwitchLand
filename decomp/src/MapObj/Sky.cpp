#include "Boss/BunbunStateBattle.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "MapObj/SkyTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::Sky::calcAnim()
{
    al::setTrans(this, *mCameraPos);
    al::LiveActor::calcAnim();
}

void al::Sky::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    mCameraPos = al::getSceneCameraPos();
    al::invalidateClipping(this);
    makeActorAppeared();
    al::trySyncStageSwitchAppear(this);
}

al::Sky::Sky(const char* name)
    : al::MapObjActor(name)
{
    mCameraPos = NULL;
}
