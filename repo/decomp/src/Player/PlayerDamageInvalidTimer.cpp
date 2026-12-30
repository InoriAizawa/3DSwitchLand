#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Types.hpp"

void PlayerDamageInvalidTimer::validateRaccoonDogWhite()
{
    mIsInvalidRaccoonDogWhite = false;
}

void PlayerDamageInvalidTimer::start(u32 frame)
{
    if (mFrame <= frame) mFrame = frame;
}

void PlayerDamageInvalidTimer::invalidateRaccoonDogWhite()
{
    mIsInvalidRaccoonDogWhite = true;
}

void PlayerDamageInvalidTimer::validateStatue()
{
    mIsInvalidStatue = false;
}

void PlayerDamageInvalidTimer::invalidateStatue()
{
    mIsInvalidStatue = true;
}

void PlayerDamageInvalidTimer::validate()
{
    mIsInvalid = false;
}

void PlayerDamageInvalidTimer::invalidate()
{
    mIsInvalid = true;
}

void PlayerDamageInvalidTimer::update()
{
    u32 frame = mFrame;
    if ((s32)frame != 0) mFrame = (s32)frame - 1;
}

PlayerDamageInvalidTimer::PlayerDamageInvalidTimer()
{
    mIsInvalid = false;
    mIsInvalidStatue = false;
    mIsInvalidRaccoonDogWhite = false;
    mFrame = 0;
}

bool PlayerDamageInvalidTimer::isInvalid()
{
    u32 frame;
    if (!mIsInvalid && !mIsInvalidStatue && !mIsInvalidRaccoonDogWhite) {
        frame = mFrame;
        if ((s32)frame == 0) return frame;
    }
    frame = 1;
    return frame;
}
