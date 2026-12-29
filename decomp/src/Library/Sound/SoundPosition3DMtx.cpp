#include "Library/Sound/SoundPosition3DMtx.hpp"
#include "Math/Vector.hpp"

al::SoundPosition3DMtx::SoundPosition3DMtx()
{

}

sead::Matrix34f* al::SoundPosition3DMtx::getMtx()
{
    return getMtxPtr();
}
