#include "Library/Controller/PadReplayRestNum.hpp"

#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Controller/PadDataPlayer.hpp"
#include "Library/Controller/PadReplayWrapper.hpp"
#include "Types.hpp"

s32 al::getPadReplayRestNum(s32 port)
{
    al::PadReplayWrapper* padReplayWrapper = al::getPadReplayWrapper(port);
    if (padReplayWrapper->mIsPlaying) {
        al::PadDataPlayer* player = padReplayWrapper->mPlayer;
        if (player) return player->getRestNum();
    }
    return 0;
}
