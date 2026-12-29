#include "Library/Sound/SoundEmitter3DSphere.hpp"

#include "Library/Sound/SoundEmitter3D.hpp"
#include "Library/Sound/SoundPosition3D.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f* al::SoundEmitter3DSphere::calcEmitPosition(const sead::Vector3f& listenerPosition)
{
    sead::Vector3f emitPosition;
    sead::Vector3f toListener;
    sead::Vector3f vector;
    al::SoundPosition3D* position = mPosition;
    vector.setSub(listenerPosition, *position->getTrans());
    f32 x5 = vector.x;
    f32 y = vector.y;
    f32 z = vector.z;
    toListener.x = x5;
    toListener.y = y;
    toListener.z = z;
    f32 radius = *mRadius;
    f32 distanceToListener = __builtin_sqrtf(x5 * x5 + y * y + z * z);
    if (!(radius >= distanceToListener)) {
        f32 radiusRate = radius / distanceToListener;
        toListener.setMul(toListener, radiusRate);
        al::SoundPosition3D* position2 = mPosition;
        emitPosition.setAdd(*position2->getTrans(), toListener);
        mEmitPosition = emitPosition;
    } else {
        mEmitPosition.x = listenerPosition.x;
        mEmitPosition.y = listenerPosition.y;
        mEmitPosition.z = listenerPosition.z;
    }
    return &mEmitPosition;
}

void al::SoundEmitter3DSphere::updateShape()
{
    al::SoundPosition3D* position = mPosition;
    position->update();
}

void al::SoundEmitter3DSphere::initShape()
{

}

al::SoundEmitter3DSphere::SoundEmitter3DSphere(al::SoundPosition3D* position, f32* radius)
    : al::SoundEmitter3D("\202\122\202\143\213\205\211\271\214\271" /* ３Ｄ球音源 */, position)
{
    mRadius = radius;
    mEmitPosition.x = 0.0f;
    mEmitPosition.y = 0.0f;
    mEmitPosition.z = 0.0f;
}
