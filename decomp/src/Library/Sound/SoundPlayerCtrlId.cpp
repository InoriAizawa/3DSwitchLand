#include "Library/Sound/SoundPlayerCtrlId.hpp"

#include "Library/Sound/SoundPlayerCtrl.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Types.hpp"

s32 al::SoundPlayerCtrl::getPlayerId()
{
    return mPlayerHandle->mPlayerId;
}
