#include "Boss/KoopaMoveTrans.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void rp::calcKoopaMoveTrans(sead::Vector3f* outTrans, Koopa* koopa, f32 rate, f32 height)
{
    KoopaMovePointKeeper* movePointKeeper = koopa->mMovePointKeeper;
    movePointKeeper->mPath->initFromUpVectorAddHeight(movePointKeeper->mStartTrans, movePointKeeper->mEndTrans, sead::Vector3f::ey, height);
    movePointKeeper->mPath->calcPosition(outTrans, rate);
}
