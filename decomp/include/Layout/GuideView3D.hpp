#pragma once

#include "Layout/GuideView3DState.hpp"
#include "Library/Layout/LayoutActor.hpp"

class GuideView3D;
class GuideView3DNrvHide;
class GuideView3DNrvWait;
namespace al { class LayoutInitInfo; }

// 0x34 bytes
class GuideView3D : public al::LayoutActor
{
public:
    GuideView3D(const al::LayoutInitInfo& info); // 0012D0B0
    virtual void control(); // 0012CD20 v1C
    void updateInput(); // 0012CEA8
    void invalidate(); // 0012CC84
    void validate(); // 0012CCA4
    void show(); // 0012CCB0

    GuideView3DState mState; // 30
};

namespace rp { void hideGuideView3D(); } // 0012D088
namespace rp { void setView3DBack(); } // 0016ADB4
namespace rp { void setView3DFront(); } // 0016AEB0

extern GuideView3DNrvHide sGuideView3DNrvHide;
extern GuideView3DNrvWait sGuideView3DNrvWait;
