#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Sound/TimerSePlayer.hpp"
#include "Sound/TimerSeState.hpp"
#include "Types.hpp"

TimerSePlayer::TimerSePlayer()
{
    mAudioKeeper = NULL;
    mState = cTimerSeState_None;
    unk10 = 0;
    mAudioKeeper = al::createAudioKeeper("TimerSePlayer", 4);
}

al::AudioKeeper* TimerSePlayer::getAudioKeeper()
{
    return mAudioKeeper;
}
