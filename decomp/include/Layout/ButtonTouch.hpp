#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// 0x20 bytes
class ButtonTouch
{
public:
    ButtonTouch(nw::lyt::Pane* pane); // 00253B74
    virtual bool isHold(); // 0032B404 v00
    virtual bool isTriggerInPane(); // 0032B4DC v04
    virtual bool isRelease(); // 0032B3B4 v08
    virtual bool isHoldInPane(); // 0032B454 v0C

    nw::lyt::Pane* mPane; // 4
    sead::Vector3f mCenter; // 8
    sead::Vector2f mSize; // 14
    bool mIsDisabled; // 1C
    u8 unk1D[0x3];
};
