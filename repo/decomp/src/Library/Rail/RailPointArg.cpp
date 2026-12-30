#include "Library/Rail/RailPointArg.hpp"

#include "Item/ItemDirectorInit.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/Rail.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

s32 al::getRailPointArg0(al::LiveActor* actor, s32 pointNo)
{
    s32 argValue;
    s32 arg = -1;
    al::ByamlIter* pointIters = actor->mRailKeeper->mRail->mPointIters[pointNo];
    if (pointIters) {
        argValue = arg;
        pointIters->tryGetIntByKey(&argValue, "Arg0");
        arg = argValue;
    }
    return arg;
}

s32 al::getRailPointNo(al::LiveActor* actor)
{
    al::RailKeeper* railKeeper = actor->mRailKeeper;
    al::Rail* rail = railKeeper->mRail;
    al::RailRider* railRider = railKeeper->mRailRider;
    if (rail->mIsClosed) return rail->getIncludedSectionIndex(railRider->mCoord);
    bool isReachedEnd = railRider->isReachedEnd();
    al::RailKeeper* railKeeper2 = actor->mRailKeeper;
    if (!isReachedEnd) return railKeeper2->mRail->getIncludedSectionIndex(railKeeper2->mRailRider->mCoord);
    return railKeeper2->mRail->mPointNum - 1;
}

void rp::appearItemSuperStarPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat)
{
    s32 superStar = (s32)((ItemDirector*)al::getSceneObj(cSceneObjId_ItemDirector))->getSuperStar(actor);
    if (superStar != 0) superStar += 0x60;
    vcall<void>(superStar, 0x8, (s32)&trans, (s32)&quat);
}

s32 al::getRailPointArg1(al::LiveActor* actor, s32 pointNo)
{
    s32 argValue;
    s32 arg = -1;
    al::ByamlIter* pointIters = actor->mRailKeeper->mRail->mPointIters[pointNo];
    if (pointIters) {
        argValue = arg;
        pointIters->tryGetIntByKey(&argValue, "Arg1");
        arg = argValue;
    }
    return arg;
}

bool al::turnToRailDir(al::LiveActor* actor, f32 degree)
{
    sead::Vector3f railDir;
    f32 z;
    al::RailRider* railRider = actor->mRailKeeper->mRailRider;
    if (!railRider->mIsGoingToEnd) {
        f32 x = -railRider->mDirection.y;
        f32 x2 = -railRider->mDirection.z;
        railDir.x = -railRider->mDirection.x;
        railDir.y = x;
        railDir.z = x2;
    } else {
        z = railRider->mDirection.z;
        copy<2>(&railDir, &railRider->mDirection);
        railDir.z = z;
    }
    return al::turnQuatToDirection(actor, railDir, degree);
}
