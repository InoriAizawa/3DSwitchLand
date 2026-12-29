#pragma once

#include "Library/Layout/LayoutActor.hpp"

class StaffRollJobNrvAppear;
class StaffRollJobNrvWait;
namespace al { class LayoutInitInfo; }

// A line of the credits that says what the people below it did.
// 0x30 bytes
class StaffRollJob : public al::LayoutActor
{
public:
    StaffRollJob(const al::LayoutInitInfo& info); // 0013E6AC
    virtual void appear(); // 0013E68C v04

};

extern StaffRollJobNrvAppear sStaffRollJobNrvAppear;
extern StaffRollJobNrvWait sStaffRollJobNrvWait;
