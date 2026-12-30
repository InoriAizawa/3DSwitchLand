#include "Library/Nw/ChannelStart.hpp"
#include "Library/Nw/DisposeCallback.hpp"
#include "Library/Nw/SoundArchiveLoaderItem.hpp"

nw::snd::internal::driver::Channel* nw::snd::internal::driver::Channel::destruct()
{
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&mDisposer);
    return this;
}
