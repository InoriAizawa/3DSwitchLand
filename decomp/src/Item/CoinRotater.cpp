#include "Item/CoinRotaterTypes.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPropertyFront.hpp"
#include "Types.hpp"

void CoinRotater::movement()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 angleFast = mAngleFast + 6.0f;
    mAngleFast = angleFast;
    f32 wrappedAngleFast = al::modf(angleFast + 360.0f, 360.0f);
    mAngleFast = wrappedAngleFast;
    vector.x = 0.0f;
    vector.y = wrappedAngleFast * 0.017453292f;
    vector.z = 0.0f;
    al::makeMtxRotateRadian(&mMtxFast, vector);
    f32 angleSlow = mAngleSlow + 3.5f;
    mAngleSlow = angleSlow;
    f32 wrappedAngleSlow = al::modf(angleSlow + 360.0f, 360.0f);
    mAngleSlow = wrappedAngleSlow;
    vector2.x = 0.0f;
    vector2.y = wrappedAngleSlow * 0.017453292f;
    vector2.z = 0.0f;
    al::makeMtxRotateRadian(&mMtxSlow, vector2);
}

CoinRotater::CoinRotater()
    : al::LiveActor("\203\122\203\103\203\223\211\361\223\135\212\307\227\235" /* コイン回転管理 */)
{
    mAngleFast = 0.0f;
    nn::math::MTX34Copy(&mMtxFast, &sIdentityMatrix34);
    mAngleSlow = 0.0f;
    nn::math::MTX34Copy(&mMtxSlow, &sIdentityMatrix34);
    al::invalidateClipping(this);
}
