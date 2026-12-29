#include "Boss/KoopaBlowDemoCamera.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Player/PuppetMoveInAir.hpp"

void Koopa::endCameraBattleEnd()
{
    al::CameraTicket* battleEndCamera = mCameras->mBattleEndCamera;
    if (!battleEndCamera) return;
    al::endCamera(battleEndCamera);
}
