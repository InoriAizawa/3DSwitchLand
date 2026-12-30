#include "Library/Sound/SeStartWithPitch.hpp"

#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::Se* al::startSeByNameWithPitchAndVolume(al::IUseAudioKeeper* user, const sead::SafeString& soundName, f32 pitch, f32 volume)
{
    al::Se* se = user->getAudioKeeper()->startSeByName(soundName, 0);
    al::setSeVolume((al::SoundVolumeControl*)se, volume);
    al::setSePitch(se, pitch);
    return se;
}
