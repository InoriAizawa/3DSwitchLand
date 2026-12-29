#include "Library/Math/QuatAxes.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/GetPlayerActor.hpp"
#include "Types.hpp"

void al::calcQuatAxes(const sead::Quatf& quat, sead::Vector3f* outSide, sead::Vector3f* outUp, sead::Vector3f* outFront)
{
    sead::Matrix34f mtx;
    makeRotation(&mtx, (sead::Quatf*)&quat);
    outSide->x = mtx.m[0][0];
    outSide->y = mtx.m[1][0];
    outSide->z = mtx.m[2][0];
    outUp->x = mtx.m[0][1];
    outUp->y = mtx.m[1][1];
    outUp->z = mtx.m[2][1];
    outFront->x = mtx.m[0][2];
    outFront->y = mtx.m[1][2];
    outFront->z = mtx.m[2][2];
}

bool rp::isPlayerBindAction()
{
    al::LiveActor* playerActor = getPlayerActor();
    s32 stateInfo = field<s32>(playerActor, 0x98);
    return vcall<bool>(stateInfo, 0xC);
}
