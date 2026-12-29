#include "Sequence/PlaySessionAddTime.hpp"

#include "Save/GameDataFlag.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Types.hpp"

void rp::addStageTimeLeft(s32 time)
{
    PlaySession* playSession = getPlaySession();
    s32 timeLeft = time * 0x16 + playSession->mTimeLeft;
    if (timeLeft < 0) {
        timeLeft = 0;
    } else if (0x55DA < timeLeft) {
        timeLeft = 0x55DA;
    }
    playSession->mTimeLeft = timeLeft;
}
