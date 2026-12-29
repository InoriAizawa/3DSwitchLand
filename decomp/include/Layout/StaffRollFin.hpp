#pragma once

#include "Library/Layout/LayoutActor.hpp"

class StaffRollFinNrvAppear;
class StaffRollFinNrvWait;
namespace al { class LayoutInitInfo; }

// The words at the very end of the credits.
// 0x30 bytes
class StaffRollFin : public al::LayoutActor
{
public:
    StaffRollFin(const al::LayoutInitInfo& info); // 0013E570
    virtual void appear(); // 0013E550 v04

};

extern StaffRollFinNrvAppear sStaffRollFinNrvAppear;
extern StaffRollFinNrvWait sStaffRollFinNrvWait;
