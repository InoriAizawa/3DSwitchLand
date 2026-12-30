#include "Library/Sound/SeStopAll.hpp"

#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Types.hpp"

void al::stopAllSe(al::IUseAudioKeeper* user, s32 fadeFrames)
{
    if (!user->getAudioKeeper()) return;
    user->getAudioKeeper()->stopAllSe(fadeFrames);
}
