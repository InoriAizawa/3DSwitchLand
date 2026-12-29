#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }
namespace al { class WipeSimple; }

// mFrameNum: how many frames the animation is to take; its own speed if that isn't above 0.
// 0x34 bytes
class al::WipeSimple : public al::LayoutActor
{
public:
    WipeSimple(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix); // 00266BA4
    virtual void appear(); // 0027E820 v04
    void startClose(s32 step); // 00266C34
    void startOpen(s32 frameNum); // 00244DA0
    bool isCloseEnd(); // 002556F0
    void startWait(); // 002556BC
    void tryStartClose(s32 step); // 001BCE38
    void tryStartOpen(s32 frameNum); // 002518E4

    s32 mFrameNum; // 30
};
