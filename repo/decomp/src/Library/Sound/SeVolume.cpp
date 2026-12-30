#include "Library/Sound/SeVolume.hpp"

#include "Layout/ButtonBaseParts.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Layout/TitleMenu.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SeDirector.hpp"
#include "Library/Sound/SeDirectorGet.hpp"
#include "Library/Sound/SoundControlParamHoldPause.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Sound/SeVolumeDirector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void DualWipe::startClose(s32 step)
{
    mUpperWipe->startClose(step);
    mLowerWipe->startClose(step);
}

void TitleMenu::setActive(bool isActive)
{
    mIsActive = isActive;
    ButtonGroup* buttons = mButtons;
    if (!isActive) {
        buttons->invalidateButtons();
        return;
    }
    buttons->resetButtons();
    s32 type = (s8)unk2D;
    if (type != 0) {
        if (type != 1) return;
        rp::invalidateButton(mButtons, 1);
        return;
    }
    al::hidePane(this, "PicBG");
    rp::invalidateButton(mButtons, 0);
    rp::validateButton(mButtons, 1, false);
    al::hidePane(this, "TxtHomeButton");
    al::hidePane(this, "TxtStartA");
    al::startPaneGroupAnim(this, "ButtonStart", "Hide", 0);
}

// Sets the volumes of all sound effect groups by a preset, for as long as it is called.
void al::holdSeVolume(const char* presetName, s32 startFrames, s32 endFrames, s32 holdFrames)
{
    al::SeDirector* seDirector = al::getSeDirector();
    ((SeVolumeModifierHolder*)field<s32>(seDirector, 0x10))->hold(1, presetName, startFrames, endFrames, holdFrames);
}

void al::setSeVolume(al::SoundVolumeControl* control, f32 volume)
{
    al::SoundControlParam* param = control->getParam();
    if (param->mVolume == volume) return;
    param->mVolume = volume;
    control->setChanged();
}

bool al::isPlayingSeByName(al::IUseAudioKeeper* user, const sead::SafeString& soundName)
{
    al::AudioKeeper* audioKeeper = user->getAudioKeeper();
    if (!audioKeeper) return (s32)audioKeeper;
    return user->getAudioKeeper()->isPlayingSe(soundName);
}
