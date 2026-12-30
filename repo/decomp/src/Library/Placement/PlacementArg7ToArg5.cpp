#include "Library/Placement/PlacementArg7ToArg5.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvFall.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg6.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

bool al::tryGetArg7(f32* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgF32(arg, *info.mPlacementInfo, "Arg7");
}

bool al::tryGetArg6(bool* arg, const al::ActorInitInfo& info)
{
    return al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg6");
}

void al::tryGetArg5(bool* arg, const al::ActorInitInfo& info)
{
    al::tryGetArgBool(arg, *info.mPlacementInfo, "Arg5");
}

void al::calcActorMtx(sead::Matrix34f* mtx, al::LiveActor* actor)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)mtx);
}

bool rp::isPlayerFigureRaccoonDogWhite()
{
    s32 v;
    if (rp::getPlayerFigure() == 6) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool rp::isPlayerInvincible()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    return vcall<bool>(stateInfo, 0x2C);
}

bool rp::isPlayerBodySensor(al::HitSensor* sensor)
{
    bool isBody = al::isSensorPlayer(sensor);
    if (isBody) {
        al::LiveActor* liveActor = sensor->mParentActor;
        if (liveActor != getPlayerActor()) {
            isBody = false;
        } else {
            if (!al::isSensorName(sensor, "Head") && !al::isSensorName(sensor, "Body")) {
                isBody = al::isSensorName(sensor, "Foot");
                if (!isBody) return isBody;
            }
            isBody = true;
        }
    }
    return isBody;
}

bool al::sendMsg43(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x2B, sender, receiver);
}

bool al::isMsgKickKouraBreak(u32 msg)
{
    return (s32)msg == 0x25 ? 1 : 0;
}
