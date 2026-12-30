#pragma once

#include "Demo/DemoBase.hpp"

class DemoLuigiRescueNrvCut;
namespace al { class ActorInitInfo; }

// 0x14 bytes
class DemoLuigiRescue : public DemoBase
{
public:
    DemoLuigiRescue(const char* stageName); // 00195590
    virtual void init(const al::ActorInitInfo& info); // 00195528 v0C
    virtual void start(); // 00195570 v10

};

extern DemoLuigiRescueNrvCut sDemoLuigiRescueNrvCut;
