#include "Library/Sound/SoundPlayerHandle.hpp"

#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundPlayerCtrl.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::SoundPlayerCtrl::SoundPlayerCtrl(sead::AudioPlayer* audioPlayer, sead::SoundPlayerHandle* playerHandle, s32 maxControlNum)
{
    mVolumeControl = NULL;
    mPlayerHandle = NULL;
    audioPlayer->getItemName(playerHandle->mPlayerId);
    mVolumeControl = new al::SoundVolumeControl(maxControlNum);
    sead::SoundPlayerHandle* p3 = new sead::SoundPlayerHandle();
    mPlayerHandle = p3;
    copy<2>(p3, playerHandle);
}

al::SoundVolumeControl* al::SoundPlayerCtrl::getVolumeControl()
{
    return mVolumeControl;
}

const char* sead::AudioPlayer::getItemName(s32 itemId)
{
    return getItemLabel(itemId);
}

// The same as 001C9DB4, the one that the game kept.
void al::SoundPlayerCtrl::updateVolume()
{
    al::SoundVolumeControl* volumeControl = getVolumeControl();
    volumeControl->getParam();
}

// The same as 003325E8, the one that the game kept.
al::SoundControlParam* al::SoundPlayerCtrl::getParamConst()
{
    al::SoundVolumeControl* volumeControl = getVolumeControl();
    return volumeControl->getParamConst();
}

// The same as 001C9DD4, the one that the game kept.
void al::SoundPlayerCtrl::setChanged()
{
    al::SoundVolumeControl* volumeControl = getVolumeControl();
    volumeControl->setChanged();
}
