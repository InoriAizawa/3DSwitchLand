#pragma once

#include "Types.hpp"

namespace al { class AnimPlayerBase; }
namespace al { class AnimResourceTable; }

// What the players have in common: the animations of the model's archive, by name.
// 0xc bytes
class al::AnimPlayerBase
{
public:
    AnimPlayerBase(); // 0024E474
    virtual bool updatePlaying() { return false; } // v00

    al::AnimResourceTable* mResourceTable; // 4
    bool mIsUpdated; // 8
    bool mIsPlaying; // 9
    u8 unkA[0x2];
};
