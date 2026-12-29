#include "Sound/PlayerVoiceMario.hpp"

#include "Library/Nw/MaterialTextureCoordinator.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Types.hpp"

bool rp::loadSoundMario(al::SeadAudioPlayer* player, s32 soundId, s32 param)
{
    return rp::loadSoundPlayerVoice(player, soundId, param, false);
}
