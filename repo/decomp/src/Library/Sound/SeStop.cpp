#include "Library/Sound/SeStop.hpp"

#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::stopSeByName(al::IUseAudioKeeper* user, const sead::SafeString& name, s32 fadeFrames)
{
    user->getAudioKeeper()->stopSe(name, fadeFrames);
}
