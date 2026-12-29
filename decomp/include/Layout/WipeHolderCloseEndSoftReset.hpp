#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class DualWipe;
class PlayerPuppet;
namespace al { class LayoutInitInfo; }
namespace al { class WipeSimple; }

// The same wipe on both screens.
// 0x8 bytes, as far as is known
class DualWipe
{
public:
    DualWipe(const char* name, const char* upperLayoutName, const char* lowerLayoutName, const al::LayoutInitInfo& info, s32 unk); // 00273614
    bool isActive(); // 00257030
    void startClose(s32 step); // 00273948
    void startOpen(s32 step); // 002737B8
    bool isCloseEnd(); // 002738A8
    void kill(); // 0025BC64
    void closeEnd(); // 0025CB70
    void tryStartClose(s32 step); // 001BCE14
    void tryStartOpen(s32 step); // 00257004

    al::WipeSimple* mUpperWipe; // 0
    al::WipeSimple* mLowerWipe; // 4
};

namespace rp { bool tryStartPuppet(PlayerPuppet** puppet); } // 00273864
