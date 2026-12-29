#include "Library/Sound/SeadAudioPlayerLoadSound.hpp"

#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::loadSeadSound(al::SeadAudioPlayer* player, s32 itemId, s32 loadFlag)
{
    sead::AudioPlayer* audioPlayer = player->mAudioPlayer;
    return vcall<bool>(audioPlayer, 0x38, itemId, loadFlag);
}
