#include "Library/Sound/SoundPosition3DTransPtr.hpp"

#include "Math/Vector.hpp"

void al::SoundPosition3DTransPtr::update()
{

}

al::SoundPosition3DTransPtr::SoundPosition3DTransPtr(sead::Vector3f* transPtr)
{
    mTransPtr = transPtr;
}

sead::Vector3f* al::SoundPosition3DTransPtr::getTransPtr()
{
    return mTransPtr;
}
