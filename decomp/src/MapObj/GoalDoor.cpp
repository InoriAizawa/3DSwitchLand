#include "MapObj/GoalDoor.hpp"

#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/GessoUpdateVelocity.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/GoalDoorNrvBind.hpp"
#include "Library/Nerve/GoalDoorNrvEnd.hpp"
#include "Library/Nerve/GoalDoorNrvIn.hpp"
#include "Library/Nerve/GoalDoorNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sead/ProjectionScreenPos.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool GoalDoor::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if (al::isMsgPlayerWallTouch(msg)) {
        mWallTouchTimer = 3;
    } else if (!rp::isMsgBindStart(msg) || mWallTouchTimer <= 0 || !rp::isPlayerOnGround() || !al::isNerve(this, &sGoalDoorNrvWait)) {
        isReceived = rp::isMsgBindInit(msg);
        if (!isReceived) return isReceived;
        mPuppet = rp::startPlayerPuppet(self, other);
        rp::invalidateStageOperation();
        al::onDrawClipping(this);
        al::setNerve(this, &sGoalDoorNrvBind);
    }
    isReceived = true;
    return isReceived;
}

void GoalDoor::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "WarpDoorKinopio", NULL);
    sead::Vector3f* trans = &al::getTrans(this);
    mInitTrans.x = trans->x;
    mInitTrans.y = trans->y;
    mInitTrans.z = trans->z;
    al::initNerve(this, &sGoalDoorNrvWait, 0);
    makeActorAppeared();
}

void GoalDoor::control()
{
    s32 wallTouchTimer = mWallTouchTimer;
    if (wallTouchTimer > 0) mWallTouchTimer = wallTouchTimer - 1;
}

void GoalDoorNrvBind::execute(al::NerveKeeper* a1)
{
    ((GoalDoor*)a1->mHost)->exeBind();
}

GoalDoor::GoalDoor(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    f32 quatY = flt((s32)data_00430504);
    f32 quatZ = data_00430508;
    f32 quatW = flt((s32)data_0043050C);
    mPuppetQuat.x = sead::Quatf::unit.x;
    mPuppetQuat.y = quatY;
    mPuppetQuat.z = quatZ;
    mPuppetQuat.w = quatW;
    mPuppetTrans = *&sead::Vector3f::zero;
    mInitTrans = *&sead::Vector3f::zero;
    f32 zeroX = sead::Vector3f::zero.x;
    f32 zeroY = sead::Vector3f::zero.y;
    f32 zeroZ = sead::Vector3f::zero.z;
    mWallTouchTimer = 0;
    mDoorFrontTrans.z = zeroZ;
    mDoorFrontTrans.x = zeroX;
    mDoorFrontTrans.y = zeroY;
    mIsCaught = false;
}

void GoalDoorNrvIn::execute(al::NerveKeeper* a1)
{
    GoalDoor* host = (GoalDoor*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "In");
        rp::startPuppetAction(host->mPuppet, sead::SafeString("DoorIn"));
    }
    if (!rp::isPuppetActionEnd(host->mPuppet)) return;
    rp::hidePuppetModel(host->mPuppet);
    al::setNerve(host, &sGoalDoorNrvEnd);
}

void GoalDoorNrvEnd::execute(al::NerveKeeper* a1)
{

}

void GoalDoorNrvWait::execute(al::NerveKeeper* a1)
{
    GoalDoor* host = (GoalDoor*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::invalidateDrawClipping(host);
    al::tryStartAction(host, "Wait");
}
