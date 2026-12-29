#pragma once

#include "Library/Layout/LayoutActor.hpp"

namespace al { class LayoutInitInfo; }
namespace al { class SimpleLayoutAppearWaitEnd; }
namespace al { class WipeSimple; }

// Suggests a break to the player.
// 0x38 bytes
class WindowInterval : public al::LayoutActor
{
public:
    WindowInterval(const al::LayoutInitInfo& info); // 001552F4
    virtual void appear(); // 0015525C v04
    virtual void kill(); // 00155228 v08
    bool tryAppear(); // 0015529C

    al::SimpleLayoutAppearWaitEnd* mGuideAButton; // 30
    al::WipeSimple* mWipeDark; // 34
};
