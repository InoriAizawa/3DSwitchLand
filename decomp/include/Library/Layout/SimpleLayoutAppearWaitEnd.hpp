#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"

namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace al { class SimpleLayoutAppearWaitEndNrvAppear; }

// 0x30 bytes
class al::SimpleLayoutAppearWaitEnd : public al::LayoutActor
{
public:
    SimpleLayoutAppearWaitEnd(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix); // 00275694
    virtual void appear(); // 001E49D4 v04
    void end(); // 002744F4
    void startWait(); // 00274500
    bool isWait(); // 0025BBCC

};

extern al::SimpleLayoutAppearWaitEndNrvAppear sSimpleLayoutAppearWaitEndNrvAppear;
