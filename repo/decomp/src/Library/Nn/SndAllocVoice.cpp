#include "Library/Nn/SndAllocVoice.hpp"

#include "Library/Nn/SndVoiceManager.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Types.hpp"

nn::snd::Voice* nn::snd::allocVoice(s32 priority, s32 callback, nw::snd::internal::driver::MultiVoice* callbackArg)
{
    return sVoiceManager.alloc(priority, callback, (s32)callbackArg);
}
