#include "Library/Placement/PlacementMatrixTR.hpp"

#include "Demo/StartEventFirstStage.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::tryGetMatrixTR(sead::Matrix34f* mtx, const al::ByamlIter& placementInfo)
{
    sead::Vector3f trans;
    sead::Vector3f rotateRadian;
    sead::Vector3f rotateDegree;
    s32 posX;
    s32 posY;
    s32 posZ;
    trans = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    rotateDegree.z = sead::Vector3f::zero.z;
    rotateDegree.x = x;
    rotateDegree.y = y;
    if (!((al::ByamlIter&)placementInfo).isValid() || !((al::ByamlIter&)placementInfo).tryGetFloatByKey((f32*)&posX, "pos_x") || !((al::ByamlIter&)placementInfo).tryGetFloatByKey((f32*)&posY, "pos_y") || !((al::ByamlIter&)placementInfo).tryGetFloatByKey((f32*)&posZ, "pos_z")) return false;
    trans.x = flt(posX);
    trans.y = flt(posY);
    trans.z = flt(posZ);
    bool isExist = al::tryGetRotate(&rotateDegree, placementInfo);
    if (isExist) {
        f32 radianZ = rotateDegree.z * 0.017453292f;
        f32 radianY = rotateDegree.y * 0.017453292f;
        rotateRadian.x = rotateDegree.x * 0.017453292f;
        rotateRadian.y = radianY;
        rotateRadian.z = radianZ;
        al::makeMtxRT(mtx, rotateRadian, trans);
        isExist = true;
    }
    return isExist;
}
