#include "Boss/Koopa.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Math/Vector.hpp"

sead::Quatf& Koopa::getMoveEndQuat()
{
    return mMovePointKeeper->mEndQuat;
}

sead::Vector3f& Koopa::getMoveEndTrans()
{
    return mMovePointKeeper->mEndTrans;
}

sead::Vector3f& Koopa::getMoveStartTrans()
{
    return mMovePointKeeper->mStartTrans;
}
