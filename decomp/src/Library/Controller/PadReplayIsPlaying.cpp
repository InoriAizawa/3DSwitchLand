#include "Library/Controller/PadReplayIsPlaying.hpp"

#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Controller/PadReplayWrapper.hpp"
#include "Types.hpp"

bool al::isPadReplaying(s32 port)
{
    al::PadReplayWrapper* padReplayWrapper = al::getPadReplayWrapper(port);
    return padReplayWrapper->mIsPlaying;
}
