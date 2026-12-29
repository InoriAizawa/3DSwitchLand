#include "Library/Sead/AudioStopper.hpp"

#include "Types.hpp"

sead::AudioStopper::AudioStopper()
{
    mAudioMgr = NULL;
}

void sead::AudioStopper::vf04()
{
    operator delete(this);
}
