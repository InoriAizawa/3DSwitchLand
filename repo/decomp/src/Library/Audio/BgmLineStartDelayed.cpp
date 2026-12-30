#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmLineNrvStartDelayed.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

// Starts the music after that many steps; if they are less than 0, it is started and paused at once.
bool al::BgmLine::startDelayed(const char* kind, s32 delay)
{
    if (!mIsActive) return false;
    mStartDelay = delay;
    mNextKind = kind;
    mKind = NULL;
    al::setNerve((al::LiveActor*)this, delay < 0 ? (al::Nerve*)&sBgmLineNrvStartPaused : &sBgmLineNrvStartDelayed);
    return true;
}
