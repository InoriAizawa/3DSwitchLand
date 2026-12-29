#include "Library/Collision/TriangleWallCode.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Scene/TitleScene.hpp"

// Of the two mixes of the music that play at once, only the one for headphones or the one for speakers can be heard.
void TitleScene::updateBgmVolume()
{
    if ((al::isPlayingSeByName(&((al::IUseAudioKeeper&)*this), "WSD_BGM_TITLE") ^ 1) != 0) {
        al::Se* se = rp::startSeUnlessMute(&((al::IUseAudioKeeper&)*this), "WSD_BGM_TITLE");
        al::Se* se2 = rp::startSeUnlessMute(&((al::IUseAudioKeeper&)*this), "WSD_BGM_TITLE_HEAD");
        if (!nn::snd::getHeadphoneStatus()) {
            if (se) al::setSeVolume((al::SoundVolumeControl*)se, 1.0f);
            if (se2) al::setSeVolume((al::SoundVolumeControl*)se2, 0.0f);
        } else {
            if (se) al::setSeVolume((al::SoundVolumeControl*)se, 0.0f);
            if (se2) al::setSeVolume((al::SoundVolumeControl*)se2, 1.0f);
        }
    }
}
