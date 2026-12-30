#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"

class CounterMarioInfoNrvAppear;
class CounterMarioInfoNrvEnd;
class CounterMarioInfoNrvFlash;
class CounterMarioInfoNrvHide;
class CounterMarioInfoNrvWait;
namespace al { class LayoutInitInfo; }

// How many lives are left, shown while the course select loads.
// 0x30 bytes
class CounterMarioInfo : public al::LayoutActor
{
public:
    CounterMarioInfo(const char* name, const al::LayoutInitInfo& info); // 0016A084
    virtual void appear(); // 0016A040 v04

};

extern CounterMarioInfoNrvHide sCounterMarioInfoNrvHide;
extern CounterMarioInfoNrvAppear sCounterMarioInfoNrvAppear;
extern CounterMarioInfoNrvWait sCounterMarioInfoNrvWait;
extern CounterMarioInfoNrvFlash sCounterMarioInfoNrvFlash;
extern CounterMarioInfoNrvEnd sCounterMarioInfoNrvEnd;
