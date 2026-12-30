#include "Sequence/PlaySessionSetTime.hpp"

#include "Save/GameDataFlag.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

// Each second on the clock counts 22 steps.
void rp::setStageTimeLeft(s32 time)
{
    PlaySession* playSession = getPlaySession();
    s32 timeLeft = time * 0x16;
    if (timeLeft < 0) {
        timeLeft = 0;
    } else if (0x55DA < timeLeft) {
        timeLeft = 0x55DA;
    }
    playSession->mTimeLeft = timeLeft;
}
