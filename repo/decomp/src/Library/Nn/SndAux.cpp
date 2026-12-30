#include "Library/Nn/SndAux.hpp"

#include "Library/Nn/SndSoftwareReverb.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Types.hpp"

void nn::snd::setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay)
{
    sMasterSettings.setAuxDelay(bus, delay);
}

void nn::snd::setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb)
{
    sMasterSettings.setAuxReverb(bus, reverb);
}
