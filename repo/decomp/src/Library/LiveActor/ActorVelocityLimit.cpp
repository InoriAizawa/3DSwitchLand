#include "Library/LiveActor/ActorVelocityLimit.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::addVecLimit(sead::Vector3f* vec, const sead::Vector3f& addVec, f32 limit)
{
    s32 b40[12];
    al::separateScalarAndDirection((f32*)((s32)b40 + 16), (sead::Vector3f*)((s32)b40 + 0x14), addVec);
    f32 x5 = field<f32>(b40, 0x14);
    f32 dirY = field<f32>(b40, 0x18);
    f32 dirZ = field<f32>(b40, 0x1C);
    if (!(x5 * x5 + dirY * dirY + dirZ * dirZ < 1.0000001e-6f)) {
        f32 currentLength = x5 * vec->x + dirY * vec->y + dirZ * vec->z;
        if (!(limit <= currentLength)) {
            f32 addLength = limit - currentLength;
            f32 addVecLength = field<f32>(b40, 0x10);
            if (!(addVecLength > addLength)) addLength = addVecLength;
            ((sead::Vector3f*)((s32)b40 + 32))->setMul(*(sead::Vector3f*)((s32)b40 + 0x14), addLength);
            copy<3>(b40, (void*)((s32)b40 + 32));
            vec->setAdd(*vec, *(sead::Vector3f*)b40);
            return true;
        }
    }
    return false;
}

s32 al::getAreaObjArg2(al::AreaObj* areaObj)
{
    s32 b10;
    s32 v2;
    al::ByamlIter* placementInfo = areaObj->mPlacementInfo;
    if (placementInfo) {
        b10 = -1;
        if (placementInfo->tryGetIntByKey(&b10, "Arg2")) {
            v2 = b10;
            return v2;
        }
    }
    v2 = -1;
    return v2;
}
