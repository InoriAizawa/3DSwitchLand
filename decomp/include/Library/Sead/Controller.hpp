#pragma once

#include "Library/Sead/ControllerBase.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

namespace sead { class Controller; }
namespace sead { class ControllerMgr; }

// Nintendo's sead::Controller: a controller with its addons (like the accelerometer) and the wrappers that read it.
// 0x15c bytes, as far as is known
class sead::Controller
{
public:
    Controller(sead::ControllerMgr* mgr); // 002D9734
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void calc(); // 002D9640 v0C
    virtual bool isConnected(); // 0036DA4C v10
    virtual void calcImpl() = 0; // v14
    virtual bool isIdle(); // 002DCB48 v18

    sead::ControllerBase mBase; // 4
    u8 mId; // 134
    u8 unk135[0x3];
    sead::ControllerMgr* mMgr; // 138
    sead::ListImpl mAddons; // 13C
    s32 mAddonsOffset; // 148
    sead::ListImpl mWrappers; // 14C
    s32 mWrappersOffset; // 158
};
