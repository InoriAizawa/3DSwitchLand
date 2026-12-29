#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Collision/CollisionMtxReset.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/JumpFlipBoard.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void JumpFlipBoard::updateRotate()
{
    sead::Vector3f shadowSize;
    if (!mIsExistRotateJoint) al::rotateQuatZDirDegree(this, mStartQuat, mRotateDegree);
    if (al::isExistShadow(this) && !mFlags.mIsHideShadow) {
        shadowSize = mShadowSize;
        f32 x5 = sinF(mRotateDegree * 0.017453292f);
        if (!(x5 > 0.0f)) x5 = -x5;
        f32 x9 = x5 * 50.0f;
        f32 x10 = cosF(mRotateDegree * 0.017453292f);
        f32 x14 = mShadowSize.x;
        if (!(x10 > 0.0f)) x10 = -x10;
        shadowSize.x = x9 + x10 * x14;
        al::setShadowSize(this, "Board", shadowSize);
    }
}
