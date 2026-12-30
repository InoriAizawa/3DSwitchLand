#include "Player/PlayerPuppetUtil.hpp"

#include "Camera/SceneCameraUtil.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/HitSensor/SensorMsg31.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolder.hpp"
#include "Player/PlayerWearBox.hpp"
#include "Player/PlayerWearBoxTypes.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The picture font's letters for a star coin that was found and for one that is still missing.
s32 rp::getCollectCoinIconChar(bool isCollected)
{
    return isCollected ? 0x43 : 0x44;
}

void PlayerWearBox::remove(const s32& kind, bool isAtGoal, bool isBlowLow)
{
    mWearFlags = mWearFlags & ~lsl(1, kind);
    mIsRemoving = true;
    PlayerBlockRemoveInfo* removeInfo = mRemoveInfo;
    removeInfo->mIsAtGoal = isAtGoal;
    removeInfo->mIsBlowLow = isBlowLow;
    rp::sendMsg31(mBoxSensors[kind], mPlayerSensor);
    mIsRemoving = false;
    mBoxSensors[kind] = NULL;
}

sead::Vector3f* al::isPadTriggerY(s32 a1)
{
    return (sead::Vector3f*)al::isPadTrigger(a1, 16);
}

sead::Vector3f* al::isPadTriggerX(s32 a1)
{
    return (sead::Vector3f*)al::isPadTrigger(a1, 8);
}

void rp::startPuppetAction(PlayerPuppet* puppet, const char* actionName)
{
    puppet->startAction(actionName);
}

void PlayerPuppet::startAction(const char* actionName)
{
    PlayerModelHolder* modelHolder = mPlayer->mModelHolder;
    al::tryStartAction(modelHolder->mModels[modelHolder->mFigure], actionName);
}
