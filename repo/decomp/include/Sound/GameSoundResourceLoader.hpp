#pragma once

#include "Library/Sound/SoundResourceLoader.hpp"
#include "Types.hpp"

class PlayerSoundReplacer;
namespace al { class SeadAudioPlayer; }

// 0x1c bytes
class GameSoundResourceLoader : public al::SoundResourceLoader
{
public:
    GameSoundResourceLoader(al::SeadAudioPlayer* audioPlayer, s32 a2); // 001B71C8

    PlayerSoundReplacer* mPlayerSoundReplacer; // 18
};
