#include "MapObj/BlockRailTerminater.hpp"

#include "Library/Collision/CollidedWall.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/BlockRail.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void BlockRailTerminater::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    registerToHolder();
    BlockRail::init(info);
    makeActorAppeared();
}

BlockRailTerminater::BlockRailTerminater(const char* name)
    : BlockRail(name)
{
    rp::createBlockRailHolder();
}

bool BlockRailTerminater::isTerminater()
{
    return true;
}

void BlockRailTerminater::calcDir(sead::Vector3f* outDir, f32 rate)
{
    al::calcFrontDir(outDir, this);
}

void BlockRailTerminater::calcPos(sead::Vector3f* outPos, f32 rate)
{
    sead::Vector3f* vector3f = &al::getTrans(this);
    f32 z = vector3f->z;
    copy<2>(outPos, vector3f);
    outPos->z = z;
}
