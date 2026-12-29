#include "Library/Math/QuatRotateX.hpp"

#include "Enemy/Wanwan.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void al::rotateQuatXDirDegree(sead::Quatf* outQuat, const sead::Quatf& quat, f32 degree)
{
    sead::Quatf rotation;
    f32 halfRadian = degree * 0.5f * 0.017453292f;
    f32 halfCos = cosF(halfRadian);
    rotation.x = sinF(halfRadian);
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    rotation.w = halfCos;
    multiplyQuat(outQuat, (sead::Quatf*)&quat, &rotation);
    sead::normalizeQuat(outQuat);
}
