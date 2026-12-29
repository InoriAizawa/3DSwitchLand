#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"

#include "Item/LifeTimer.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeList.hpp"
#include "Library/Sound/SoundName.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::AudioKeeper::isPlayingSe(const sead::SafeString& name)
{
    s32 v;
    if (mSeList->mPlayingNum <= 0) {
        v = 0;
    } else {
        s32 v2 = al::getSoundId(name);
        v = (s32)mSeList->tryFindPlayingSe(v2);
        if (v != 0) v = 1;
    }
    return v;
}

al::Se* al::tryFindPlayingSe(al::IUseAudioKeeper* user, const sead::SafeString& name)
{
    al::AudioKeeper* audioKeeper6 = user->getAudioKeeper();
    return audioKeeper6->mSeList->tryFindPlayingSe(al::getSoundId(name));
}

bool LifeTimer::isBlinkStep()
{
    s32 v2;
    s32 time = mTime;
    if (time <= mBlinkStartTime) {
        s32 v = !mIsSteadyBlink ? (time < 0x2D ? 3 : 5) : 4;
        if (time % v == 0) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}
