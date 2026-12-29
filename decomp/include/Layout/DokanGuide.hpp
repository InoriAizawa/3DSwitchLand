#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"

namespace al { class LayoutInitInfo; }

// The hint above a pipe to press crouch.
// 0x34 bytes
class DokanGuide : public al::LayoutActor
{
public:
    DokanGuide(const al::LayoutInitInfo& info, sead::Vector3f* dokanTrans); // 00269954
    virtual void control(); // 00118E48 v1C
    void tryAppear(); // 00214604
    void tryEnd(); // 00269800

    sead::Vector3f* mDokanTrans; // 30
};
