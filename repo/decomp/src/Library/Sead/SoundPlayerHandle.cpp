#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Types.hpp"

sead::SoundPlayerHandle::SoundPlayerHandle(nw::snd::SoundPlayer* soundPlayer, s32 playerId)
{
    mSoundPlayer = soundPlayer;
    mPlayerId = playerId;
}
