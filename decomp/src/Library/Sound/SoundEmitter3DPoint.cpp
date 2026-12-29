#include "Library/Sound/SoundEmitter3DPoint.hpp"

#include "Library/Sound/SoundEmitter3D.hpp"
#include "Library/Sound/SoundPosition3D.hpp"
#include "Math/Vector.hpp"

sead::Vector3f* al::SoundEmitter3DPoint::calcEmitPosition(const sead::Vector3f& listenerPosition)
{
    al::SoundPosition3D* position = mPosition;
    return position->getTransPtr();
}

void al::SoundEmitter3DPoint::updateShape()
{
    al::SoundPosition3D* position = mPosition;
    position->update();
}

void al::SoundEmitter3DPoint::initShape()
{

}

al::SoundEmitter3DPoint::SoundEmitter3DPoint(al::SoundPosition3D* position)
    : al::SoundEmitter3D("\202\122\202\143\223\137\211\271\214\271" /* ３Ｄ点音源 */, position)
{

}
