#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/SoundThreadPlayerCallback.hpp"
#include "Library/Nw/WaveSoundPlayer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"

void nw::snd::internal::driver::WaveSoundPlayer::invalidateData(void* start, void* end)
{
    if (mIsActive) {
        void* waveSoundFile = mWaveSoundFile;
        if (start <= waveSoundFile && waveSoundFile <= end && mIsStarted) {
            nw::snd::internal::driver::SoundThread::getInstance()->unregisterPlayerCallback((nw::snd::internal::driver::PlayerCallback*)&((nw::snd::internal::driver::SoundThreadPlayerCallback&)*this));
            mIsStarted = false;
        }
    }
}
