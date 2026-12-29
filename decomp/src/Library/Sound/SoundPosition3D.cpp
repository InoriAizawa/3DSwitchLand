#include "Library/Sound/SoundPosition3D.hpp"
#include "Math/Vector.hpp"

al::SoundPosition3D::SoundPosition3D()
{

}

sead::Vector3f* al::SoundPosition3D::getTrans()
{
    return getTransPtr();
}
