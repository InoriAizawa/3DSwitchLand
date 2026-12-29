#include "Library/Nw/StreamChannel.hpp"

#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"

void nw::snd::internal::driver::StreamChannel::appendWaveBuffer(nn::snd::WaveBuffer* buffer, bool isLast)
{
    nw::snd::internal::driver::MultiVoice* voice = mVoice;
    if (!voice) return;
    voice->appendWaveBuffer(0, buffer, isLast);
}

nw::snd::internal::driver::StreamChannel::StreamChannel()
{

}
