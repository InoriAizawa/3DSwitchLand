#include "MapObj/EntranceCameraObj.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Library/Camera/CameraDashAngleTunerUpdate.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/EntranceCameraObjNrvEndByPlayerLand.hpp"
#include "Library/Nerve/EntranceCameraObjNrvEndByPlayerMove.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void EntranceCameraObj::initAfterPlacement()
{
    if (al::isAlive(this) == 0) return;
    al::startCamera(mCameraTicket);
}

void EntranceCameraObj::init(const al::ActorInitInfo& info)
{
    s32 b18[1];
    al::initActorSRT(this, info);
    al::initExecutorMapObjMovement(this, info);
    s32 v6 = rp::getCameraIdArg(info);
    mCameraTicket = rp::initEntranceCamera(v6, al::getTrans(this));
    field<u8>(b18, 0x0) = 0;
    al::tryGetArg0((bool*)b18, info);
    if (field<u8>(b18, 0x0) == 0) {
        al::initNerve(this, &sEntranceCameraObjNrvEndByPlayerMove, 0);
    } else {
        al::initNerve(this, &sEntranceCameraObjNrvEndByPlayerLand, 0);
    }
    if (rp::getCheckpointIndex() != v6) {
        makeActorDead();
        return;
    }
    makeActorAppeared();
}

EntranceCameraObj::EntranceCameraObj(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mCameraTicket = NULL;
    mPlayerStartPos = *&sead::Vector3f::zero;
}

s32 al::isAlive(al::LiveActor* a1)
{
    return !a1->mFlags.mIsDead ? 1 : 0;
}

al::CameraTicket* rp::initEntranceCamera(s32 id, const sead::Vector3f& trans)
{
    return al::initCameraTicket("Entrance", id, 2, (sead::Vector3f*)&trans);
}

void EntranceCameraObjNrvEndByPlayerMove::execute(al::NerveKeeper* a1)
{
    f32 y;
    EntranceCameraObj* host = (EntranceCameraObj*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::invalidateCameraOperation();
        sead::Vector3f* vector3f = &rp::getPlayerTrans();
        f32 x9 = vector3f->x;
        y = vector3f->y;
        host->mPlayerStartPos.z = vector3f->z;
        host->mPlayerStartPos.x = x9;
        host->mPlayerStartPos.y = y;
    }
    sead::Vector3f* vector3f2 = &rp::getPlayerTrans();
    f32 x10 = host->mPlayerStartPos.x - vector3f2->x;
    f32 x11 = host->mPlayerStartPos.y - vector3f2->y;
    f32 x12 = host->mPlayerStartPos.z - vector3f2->z;
    if (__builtin_sqrtf(x10 * x10 + x11 * x11 + x12 * x12) <= 20.0f) return;
    al::endCamera(host->mCameraTicket);
    rp::validateCameraOperation();
    host->kill();
}

void EntranceCameraObjNrvEndByPlayerLand::execute(al::NerveKeeper* keeper)
{
    EntranceCameraObj* host = (EntranceCameraObj*)keeper->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) rp::invalidateCameraOperation();
    if (rp::isPlayerOnGround()) {
        al::endCamera(host->mCameraTicket);
        rp::validateCameraOperation();
        host->kill();
    }
}
