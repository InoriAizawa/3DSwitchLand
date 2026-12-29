#pragma once

#include "Library/Sead/AccelerometerAddon.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class Controller; }
namespace sead { class ControllerAccelerometerAddon; }

// 0x2c bytes
class sead::ControllerAccelerometerAddon : public sead::AccelerometerAddon
{
public:
    SEAD_RTTI_OVERRIDE(sead::ControllerAccelerometerAddon, sead::AccelerometerAddon);
    ControllerAccelerometerAddon(sead::Controller* controller); // 002E1814
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool calc(); // 002E1720 v0C

    sead::ListNode mListNode; // 4
    u8 mId; // C
    u8 unkD[0x3];
    sead::Controller* mController; // 10
    bool mIsValid; // 14
    u8 unk15[0x3];
    sead::Vector3f mAcceleration; // 18
    u16 mRawX; // 24
    u16 mRawY; // 26
    u16 mRawZ; // 28
    u8 unk2A[0x2];
};
