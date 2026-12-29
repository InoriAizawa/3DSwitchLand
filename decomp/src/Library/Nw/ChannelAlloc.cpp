#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Types.hpp"

nw::snd::internal::driver::Channel* nw::snd::internal::driver::Channel::alloc(s32 voiceNum, s32 priority, s32 callback, s32 callbackArg)
{
    nw::snd::internal::driver::Channel* channel = nw::snd::internal::driver::ChannelManager::getInstance()->alloc();
    nw::snd::internal::driver::Channel* newChannel = channel;
    if (newChannel) {
        newChannel->mIsAllocated = true;
        nw::snd::internal::driver::MultiVoice* multiVoice = nw::snd::internal::driver::MultiVoiceManager::getInstance()->alloc(voiceNum, priority, (s32)&nw::snd::internal::driver::Channel::voiceCallback, (s32)newChannel);
        if (multiVoice) {
            newChannel->mVoice = multiVoice;
            newChannel->initParam(callback, callbackArg);
            return newChannel;
        }
        nw::snd::internal::driver::ChannelManager::getInstance()->free(newChannel);
        channel = NULL;
    }
    return channel;
}
