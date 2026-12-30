#pragma once

#include "Library/Sound/SoundLimiter.hpp"

namespace al { class SoundDirector; }
namespace al { class SoundLimiterFrame; }

// Stops sounds of which more than LimitFramePlayingNum started within LimitFrameFrame frames.
// 0x4 bytes
class al::SoundLimiterFrame : public al::SoundLimiter
{
public:
    SoundLimiterFrame(); // 001E6FE0
    virtual void doLimit(al::SoundDirector* director); // 001E6EBC v0C

};
