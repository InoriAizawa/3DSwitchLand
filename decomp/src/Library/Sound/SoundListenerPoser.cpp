#include "Library/Sound/SoundListenerPoser.hpp"

#include "Raw.hpp"
#include "System/SafeString.hpp"

al::SoundListenerPoser::SoundListenerPoser(const sead::SafeString& name)
{
    mName.mStringTop = name.mStringTop;
}

const sead::SafeString& al::SoundListenerPoser::getName()
{
    return mName;
}
