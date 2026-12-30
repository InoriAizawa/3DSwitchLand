#include "Boss/KoopaMovePoint.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaAttackKind.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointKind.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Types.hpp"

bool Koopa::isPunchPoint()
{
    s32 v;
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    if (movePointKeeper->mPointIndex != -1) {
        KoopaMovePoint* currentPoint = movePointKeeper->getCurrentPoint();
        if (currentPoint->mKind == cKoopaMovePointKind_Punch) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}

sead::Vector3f* rp::calcDirToLastKoopaSwitch(sead::Vector3f* outDir, Koopa* koopa)
{
    sead::Vector3f vector;
    sead::Vector3f toSwitch;
    sead::Vector3f* vector3f = &al::getTrans(koopa->mParts->mLastSwitch);
    vector.setSub(*vector3f, al::getTrans(koopa));
    toSwitch = vector;
    al::normalize(outDir, toSwitch);
    return outDir;
}

bool Koopa::isThrowPoint()
{
    KoopaMovePoint* currentPoint = mMovePointKeeper->getCurrentPoint();
    return currentPoint->mAttackKind == cKoopaAttackKind_Throw ? 1 : 0;
}

void Koopa::onStageSwitchBySwitch()
{
    KoopaSwitch* p = mParts->mSwitch;
    if (!p) return;
    p->onStageSwitch();
}
