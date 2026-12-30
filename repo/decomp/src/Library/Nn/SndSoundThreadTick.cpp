#include "Library/Nn/SndSoundThreadTick.hpp"

#include "Library/Sead/AudioSystemCtr.hpp"

nn::os::Tick nn::snd::getSoundThreadTick()
{
    return nn::snd::SoundThread::getInstance()->mTick;
}
