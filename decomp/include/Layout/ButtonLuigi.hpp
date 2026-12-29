#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

class ButtonGroup;
namespace al { class LayoutInitInfo; }

// The course select's button that changes between Mario and Luigi.
// 0x3c bytes
class ButtonLuigi : public al::LayoutActor
{
public:
    ButtonLuigi(const al::LayoutInitInfo& info); // 0017C180
    virtual void appear(); // 0017C0F0 v04
    virtual void kill(); // 0017C0D4 v08
    bool isDecided(); // 0017C09C

    ButtonGroup* mButtonGroup; // 30
    s32 mButtonId; // 34
    bool mIsActive; // 38
    u8 unk39[0x3];
};
