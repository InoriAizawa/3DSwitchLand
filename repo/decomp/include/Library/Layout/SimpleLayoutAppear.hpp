#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"

namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppear; }

// A layout that only plays its Appear animation.
// 0x30 bytes
class al::SimpleLayoutAppear : public al::LayoutActor
{
public:
    SimpleLayoutAppear(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix); // 002756EC
    virtual void appear(); // 001D9C30 v04

};
