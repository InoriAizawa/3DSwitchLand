#include "Library/Math/VectorCalc.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::LookAtCamera::LookAtCamera()
{
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix34);
    mPos.x = 0.0f;
    mPos.y = 0.0f;
    mPos.z = 10.0f;
    mAt.x = 0.0f;
    mAt.y = 0.0f;
    mAt.z = 0.0f;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
}

void sead::LookAtCamera::doUpdateMatrix(sead::Matrix34f* out)
{
    sead::Vector3f back;
    sead::Vector3f upDir;
    sead::Vector3f side;
    if (mPos.x == mAt.x && mPos.y == mAt.y && mPos.z == mAt.z) return;
    back = mPos;
    back.setSub(back, mAt);
    back.normalize();
    crossProduct(&side, &mUp, &back);
    side.normalize();
    crossProduct(&upDir, &back, &side);
    f32 posX = mPos.x;
    f32 sideX = side.x;
    f32 posY = mPos.y;
    f32 posZ = mPos.z;
    f32 sideTrans = -(sideX * posX + side.y * posY + side.z * posZ);
    f32 upTrans = -(upDir.z * posZ + (upDir.x * posX + upDir.y * posY));
    f32 backX = back.x;
    f32 backY = back.y;
    f32 backZ = back.z;
    out->m[0][0] = sideX;
    out->m[0][1] = side.y;
    out->m[0][2] = side.z;
    out->m[0][3] = sideTrans;
    out->m[1][0] = upDir.x;
    out->m[1][1] = upDir.y;
    out->m[1][2] = upDir.z;
    out->m[1][3] = upTrans;
    out->m[2][0] = back.x;
    out->m[2][1] = back.y;
    out->m[2][2] = back.z;
    out->m[2][3] = -(backZ * posZ + (backX * posX + backY * posY));
}
