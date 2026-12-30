#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutAppearWait; }
namespace al { class LayoutInitInfo; }

// The pause menu of the course select screen.
// 0x3c bytes
class PauseMenuMap : public al::LayoutActor
{
public:
    PauseMenuMap(const char* name, const al::LayoutInitInfo& info); // 0013DCC4
    virtual void appear(); // 0013DC60 v04
    virtual void kill(); // 0013DC34 v08
    bool isEnd(); // 00327460
    bool isSaveEnd(); // 00327490

    ButtonGroup* mButtonGroup; // 30
    al::LayoutAppearWait* mUpperLayout; // 34
    u8 unk38; // 38
    u8 unk39[0x3];
};
