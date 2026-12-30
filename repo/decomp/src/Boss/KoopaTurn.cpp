#include "Boss/Koopa.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void Koopa::turnToTargetFromMovePoint(const sead::Vector3f& target, f32 degree)
{
    sead::Vector3f vector;
    sead::Vector3f dir;
    vector.setSub(target, mMovePointKeeper->mEndTrans);
    dir = vector;
    if (!al::normalizeOrZero(&dir)) rp::turnToDirDegree(this, dir, degree);
}

bool Koopa::selectMovePointInRange()
{
    KoopaMovePointKeeper* movePointKeeper = mMovePointKeeper;
    s32 v = movePointKeeper->findPointInRange(rp::getPlayerPos());
    s32 pointIndex = v;
    if (v == -1) {
        if (movePointKeeper->mPointIndex != -1) return false;
        pointIndex = 0;
    }
    movePointKeeper->setPoint(pointIndex);
    return true;
}
