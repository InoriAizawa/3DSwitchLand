#include "Sound/SoundSystemCreate.hpp"

#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeParts.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundActionInfoFind.hpp"
#include "Raw.hpp"
#include "Sound/AudioModule.hpp"
#include "Sound/GameSoundDataBase.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern const char* cDefaultSoundDataPath;

void SoundSystem::createAndLoadDataBase()
{
    AudioModule b1c;
    mDataBaseHolder = new al::SoundDataBaseHolder();
    mDataBase = new GameSoundDataBase();
    mDataBase->load(cDefaultSoundDataPath);
    mDataBaseHolder->mDataBase = mDataBase;
    mDataBase->loadStationed(mResourceLoader);
    b1c = cAudioModule_DataBaseHolder;
    setModule(&b1c, mDataBaseHolder);
}

void SoundSystem::createDefaultSeDirector()
{
    al::SeDirector* p = new al::SeDirector();
    mSeDirector = p;
    vcall<void>(p, 0x0, (s32)mAudioPlayer->mAudioPlayer, cInvalidSoundPlayerId);
}
