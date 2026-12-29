#include "MapObj/RailLineParts.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/RailLineNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/RailLine.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void RailLine::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "RailLine", NULL);
    al::initNerve(this, &sRailLineNrvWait, 0);
    if (al::isExistJoint(this, "Top")) {
        al::initJointLocalTransController(this, &mTopTrans, "Top");
        al::initJointLocalXRotator(this, &sRailLineTopRotate.x, "Top");
        al::initJointLocalYRotator(this, &sRailLineTopRotate.y, "Top");
        al::initJointLocalZRotator(this, &sRailLineTopRotate.z, "Top");
    }
    makeActorAppeared();
}

RailLine::RailLine(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTopTrans = *&sead::Vector3f::zero;
    mClippingCenter = *&sead::Vector3f::zero;
    mStartPos = *&sead::Vector3f::zero;
    f32 zeroX = sead::Vector3f::zero.x;
    f32 zeroY = sead::Vector3f::zero.y;
    mEndPos.z = sead::Vector3f::zero.z;
    mEndPos.x = zeroX;
    mEndPos.y = zeroY;
}

void RailLineNrvWait::execute(al::NerveKeeper* a1)
{

}
