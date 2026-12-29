#include "Library/Nerve/BarrelNrvMove.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Library/Camera/CameraLookDir.hpp"
#include "Library/LiveActor/ActorOnGroundStep.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/Barrel.hpp"
#include "Math/Vector.hpp"

const char* BarrelNrvMove::getActionName()
{
    return "Move";
}

void BarrelNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f cameraLookDir;
    sead::Vector3f cameraToBarrel;
    Barrel* host = (Barrel*)a1->mHost;
    al::calcCameraLookDir(&cameraLookDir);
    sead::Vector3f* vector3f = &al::getTrans(host);
    cameraToBarrel.setSub(*vector3f, *al::getSceneCameraPos());
    if (cameraLookDir.x * cameraToBarrel.x + cameraLookDir.y * cameraToBarrel.y + cameraLookDir.z * cameraToBarrel.z >= -500.0f) {
        bool isOnGround = al::isOnGround_002684F8(host, 0);
        host->controlRolling(isOnGround);
        host->rotateByRolling(isOnGround);
        if (!isOnGround) al::startNerveAction(host, "Fall");
    } else {
        host->makeActorDead();
    }
}
