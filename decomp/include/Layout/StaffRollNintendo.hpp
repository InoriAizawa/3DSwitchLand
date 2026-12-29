#pragma once

#include "Library/Layout/LayoutActor.hpp"

namespace al { class LayoutInitInfo; }

// The Nintendo logo at the end of the staff roll.
// 0x30 bytes
class StaffRollNintendo : public al::LayoutActor
{
public:
    StaffRollNintendo(const al::LayoutInitInfo& info); // 00184DA0
    virtual void appear(); // 00184D80 v04

};
