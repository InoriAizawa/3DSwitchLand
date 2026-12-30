#include "Library/Nw/SoundSystem.hpp"

#include "Library/Sead/AudioSystemCtr.hpp"

bool nw::snd::isInitialized()
{
    return sIsSoundSystemInitialized;
}
