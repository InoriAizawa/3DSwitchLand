#pragma once

#include "Demo/DemoBase.hpp"

class DemoDefaultNrvCut1;
class DemoDefaultNrvCut2;
class DemoDefaultNrvCut3;
class DemoDefaultNrvCut4;
class DemoDefaultNrvCut5;
namespace al { class ActorInitInfo; }

// For demo stages without a class of their own: plays the cameras one after the other; the A button goes on to the next one.
// 0x14 bytes
class DemoDefault : public DemoBase
{
public:
    DemoDefault(const char* stageName); // 00140B4C
    virtual void init(const al::ActorInitInfo& info); // 00140AE4 v0C
    virtual void start(); // 00140B2C v10

};

extern DemoDefaultNrvCut1 sDemoDefaultNrvCut1;
extern DemoDefaultNrvCut2 sDemoDefaultNrvCut2;
extern DemoDefaultNrvCut3 sDemoDefaultNrvCut3;
extern DemoDefaultNrvCut4 sDemoDefaultNrvCut4;
extern DemoDefaultNrvCut5 sDemoDefaultNrvCut5;
