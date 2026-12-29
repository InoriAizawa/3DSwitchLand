#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"

namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWait; }

// 0x30 bytes
class al::SimpleLayoutAppearWait : public al::LayoutActor
{
public:
    SimpleLayoutAppearWait(const char* name, const char* archiveName, const al::LayoutInitInfo& info); // 002699D0
    virtual void appear(); // 001E22F8 v04

};
