#include "Library/Sound/AudioSystem.hpp"

#include "Library/Sound/AudioSystemBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::AudioSystem::init()
{
    al::AudioSystemBase::init();
    vcall<void>(this, 0x1C);
    vcall<void>(this, 0x20);
    vcall<void>(this, 0x24);
    vcall<void>(this, 0x28);
    vcall<void>(this, 0x2C);
}

al::AudioSystem::AudioSystem()
{
    mResourceLoader = NULL;
    mDataBaseHolder = NULL;
    mDataBase = NULL;
    mListenerList = NULL;
    mSeDirector = NULL;
    mSoundDirector = NULL;
}
