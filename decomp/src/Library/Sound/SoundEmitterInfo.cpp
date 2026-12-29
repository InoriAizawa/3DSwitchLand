#include "Library/Sound/SoundEmitterInfo.hpp"
#include "Types.hpp"

al::SoundEmitterInfo::SoundEmitterInfo()
{
    mName = NULL;
    mJointName = NULL;
    mOffset.x = 0.0f;
    mOffset.y = 0.0f;
    mOffset.z = 0.0f;
    mSoundSource = NULL;
}
