#include "Library/Sead/SafeString.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Sound/AudioSystemUtil.hpp"
#include "Library/Sound/SoundActionInfoFind.hpp"
#include "Sound/AudioModule.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::SoundDataBaseHolder* al::getSoundDataBaseHolder(void* a1)
{
    AudioModule b8;
    SoundSystem* soundSystem = al::getModuleAudioSystem();
    b8 = cAudioModule_DataBaseHolder;
    return (al::SoundDataBaseHolder*)soundSystem->getModule(&b8);
}

al::ActorSeInfo::ActorSeInfo()
    : mUserName("")
{
    mTransPtr = NULL;
    mMaxSeNum = 4;
    mBaseMtx = NULL;
    mDataBaseHolder = al::getSoundDataBaseHolder(NULL);
    mResourceLoader = al::getSoundResourceLoader();
}

sead::SafeString* sead::constructSafeString(sead::SafeString* string, const char* text)
{
    new (string) sead::SafeString(text);
    return string;
}

void sead::SafeString::assureTermination() const
{

}
