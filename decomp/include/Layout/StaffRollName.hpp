#pragma once

#include "Library/Layout/LayoutActor.hpp"

namespace al { class LayoutInitInfo; }

// 0x30 bytes
class StaffRollName : public al::LayoutActor
{
public:
    StaffRollName(const al::LayoutInitInfo& info); // 001440C8
    virtual void appear(); // 001440A8 v04

};
