#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class ByamlIter; }

// Lowers sounds as one of the presets says while the player is inside.
// 0x58 bytes
class AudioVolumeSettingArea : public al::AreaObj
{
public:
    AudioVolumeSettingArea(const char* name); // 001A16E8
    virtual void init(const al::ByamlIter& placementInfo); // 001A1694 v08

    const char* mPresetName; // 4C
    s32 mStartFrames; // 50
    s32 mEndFrames; // 54
};
