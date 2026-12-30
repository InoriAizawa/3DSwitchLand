#pragma once

#include "Library/Layout/LayoutActor.hpp"

class CounterMarioNrvAppear;
namespace al { class LayoutInitInfo; }

// 0x30 bytes
class CounterMario : public al::LayoutActor
{
public:
    CounterMario(const al::LayoutInitInfo& info); // 0013687C
    virtual void appear(); // 00136834 v04

};

extern CounterMarioNrvAppear sCounterMarioNrvAppear;
