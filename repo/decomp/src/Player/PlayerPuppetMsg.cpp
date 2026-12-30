#include "Player/PlayerPuppetMsg.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Library/Camera/CameraDashAngleTunerUpdate.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/SceneObjHolderGetObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool rp::isMsgBindCancel(u32 msg)
{
    return (s32)msg == 0x3A ? 1 : 0;
}

// Turns off what the player can do besides moving: the camera, the pause menu and the stocked item.
void rp::invalidateStageOperation()
{
    rp::invalidateCameraOperation();
    al::ISceneObj* iSceneObj = al::tryGetSceneObj(cSceneObjId_ItemStockDirector);
    if (!iSceneObj || (u32)(s32)iSceneObj == (u32)8) return;
    ((ItemStockDirector*)((u8*)iSceneObj + -0x8))->invalidateInput();
}

void rp::calcPlayerFrontDir(sead::Vector3f* outDir)
{
    al::calcFrontDir(outDir, getPlayerActor());
}

void al::calcFrontDir(sead::Vector3f* frontDir, al::LiveActor* actor)
{
    s32 actorMtx[12];
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    vcall<void>(poseKeeper, 0x40, (s32)actorMtx);
    frontDir->x = field<f32>(actorMtx, 0x8);
    frontDir->y = field<f32>(actorMtx, 0x18);
    frontDir->z = field<f32>(actorMtx, 0x28);
}

sead::Vector3f& rp::getPuppetTrans(PlayerBindPuppet* puppet)
{
    return puppet->getTrans();
}

PlayerBindPuppet* rp::startPlayerPuppet(al::HitSensor* self, al::HitSensor* other)
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 puppet = field<s32>(playerActor, 0x94);
    vcall<void>(puppet, 0x0, (s32)self, (s32)other);
    return (PlayerBindPuppet*)puppet;
}

bool rp::isMsgBindInit(u32 msg)
{
    return (s32)msg == 0x38 ? 1 : 0;
}

bool rp::isPlayerOnGround()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    return vcall<bool>(stateInfo, 0x0);
}

bool rp::isMsgBindStart(u32 msg)
{
    return (s32)msg == 0x37 ? 1 : 0;
}

bool al::isMsgPlayerBoomerangBreak(u32 msg)
{
    return (s32)msg == 0x17 ? 1 : 0;
}

bool al::isMsg41(u32 msg)
{
    return (s32)msg == 0x29 ? 1 : 0;
}
