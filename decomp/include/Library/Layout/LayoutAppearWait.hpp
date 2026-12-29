#pragma once

#include "Library/Layout/LayoutActor.hpp"

namespace al { class LayoutAppearWait; }

// Appears and waits, until it is told to end.
// 0x30 bytes, as far as is known
class al::LayoutAppearWait : public al::LayoutActor
{
public:
    LayoutAppearWait();
    virtual void appear(); // 001BEFAC v04
    void end(); // 0021425C

};
