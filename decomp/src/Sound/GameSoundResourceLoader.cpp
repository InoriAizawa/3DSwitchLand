#include "Sound/GameSoundResourceLoaderParts.hpp"

#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Sound/GameSoundResourceLoader.hpp"
#include "Types.hpp"

GameSoundResourceLoader::GameSoundResourceLoader(al::SeadAudioPlayer* audioPlayer, s32 a2)
    : al::SoundResourceLoader(6, 0x200, audioPlayer, a2)
{
    mPlayerSoundReplacer = NULL;
}
