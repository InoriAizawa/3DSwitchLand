#include "Library/Sound/SeDirectorParts.hpp"

#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeParts.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundPlayerCtrl.hpp"
#include "Library/Sound/SoundPlayerList.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Ends the pause when nobody has held it for two frames; says whether something changed.
bool al::SoundControlParam::updatePause()
{
    s32 v;
    s32 pauseHoldFrames = mPauseHoldFrames;
    if (pauseHoldFrames > 0) {
        mPauseHoldFrames = pauseHoldFrames - 1;
    } else if (pauseHoldFrames == 0) {
        mPauseHoldFrames = -1;
        if (mIsPause) mIsPause = false;
        v = 1;
        return v;
    }
    v = 0;
    return v;
}

void al::SeDirector::update()
{
    al::SoundVolumeControl* pauseVolumeControl = mPauseVolumeControl;
    if (!pauseVolumeControl->getParam()->updatePause()) return;
    pauseVolumeControl->setChanged();
}

void al::SeDirector::init(sead::AudioPlayer* audioPlayer, s32 exceptPlayerId)
{
    mVolumeControl = new al::SoundVolumeControl(0);
    mPauseVolumeControl = new al::SoundVolumeControl(1);
    al::SoundPlayerList* p5 = new al::SoundPlayerList(audioPlayer, 7);
    mPlayerList = p5;
    (p5)->addVolumeControlAll(mVolumeControl);
    if (exceptPlayerId != cInvalidSoundPlayerId) mPlayerList->addVolumeControlExcept(mPauseVolumeControl, exceptPlayerId);
}

al::SeDirector::SeDirector()
{
    mVolumeControl = NULL;
    mPauseVolumeControl = NULL;
    mPlayerList = NULL;
}

void al::SoundPlayerList::addVolumeControlAll(al::SoundVolumeControl* control)
{
    for (s32 i = 0; mPlayerCtrls.mPtrNum > i; i++) {
        ((al::Se*)mPlayerCtrls.unsafeAt(i))->addVolumeControl(control);
    }
}

void al::SoundPlayerList::addVolumeControlExcept(al::SoundVolumeControl* control, s32 exceptPlayerId)
{
    for (s32 i = 0; mPlayerCtrls.mPtrNum > i; i++) {
        al::SoundPlayerCtrl* p = mPlayerCtrls.unsafeAt(i);
        if (p->getPlayerId() != exceptPlayerId) ((al::Se*)p)->addVolumeControl(control);
    }
}
