#include "Library/Sound/SeActionTryStart.hpp"

#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "System/SafeString.hpp"

void al::tryStartSeByAction(al::IUseAudioKeeper* user, const sead::SafeString& actionName)
{
    if (!user->getAudioKeeper()) return;
    user->getAudioKeeper()->startSeByAction(actionName);
}
