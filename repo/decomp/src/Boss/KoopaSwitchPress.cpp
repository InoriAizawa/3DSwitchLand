#include "Boss/KoopaSwitchPress.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void Koopa::breakSwitchPillars()
{
    KoopaSwitch* p = mParts->mSwitch;
    if (!p) return;
    p->breakPillars();
}

// A place where Bowser can be hurt, or any other one if the area has none.
void Koopa::selectMovePointOpening(const sead::Vector3f& trans, s32 areaId)
{
    if (!mMovePointKeeper->selectNearestPoint(trans, areaId, 1, false)) mMovePointKeeper->selectNearestPoint(trans, areaId, -2, false);
}

void Koopa::startCameraBattleEnd()
{
    al::CameraTicket* battleEndCamera = mCameras->mBattleEndCamera;
    if (!battleEndCamera) return;
    al::startCamera(battleEndCamera);
}
