#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class PaneMovement;
namespace al { class LayoutInitInfo; }

// A picture of the photo album or the end roll; its panes move when the console is shaken.
// 0x48 bytes
class PhotoLayout : public al::LayoutActor
{
public:
    PhotoLayout(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix); // 0025E894
    virtual void appear(); // 001301E4 v04
    virtual void control(); // 0013028C v1C
    void startSave(); // 001301D8
    void startWait(); // 00130290
    void startEnd(); // 00213704
    void updateMovement(); // 00213A58
    bool isEnableSkip(); // 00326A24

    const char* mArchiveName; // 30
    PaneMovement** mPaneMovements; // 34
    s32 mPaneMovementNum; // 38
    s32 mNoShakeStep; // 3C
    s32 mSkipStartFrame; // 40
    bool mIsStopMovement; // 44
    bool mIsIgnoreAccel; // 45
    u8 unk46[0x2];
};
