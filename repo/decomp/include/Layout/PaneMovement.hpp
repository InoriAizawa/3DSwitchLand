#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"

class PhotoLayout;
namespace al { class ByamlIter; }

// Something on a photo that moves when the player shakes the console.
// 0xc bytes, as far as is known
class PaneMovement : public al::NerveExecutor
{
public:
    PaneMovement(const char* name, PhotoLayout* layout); // 00278BCC
    virtual void init(const al::ByamlIter& iter); // 0013D940 v0C
    virtual void reset(); // 0013D944 v10
    virtual void applyAccel(const sead::Vector3f& accel); // 0013D948 v14
    virtual void shake(); // 0013D93C v18

    PhotoLayout* mLayout; // 8
};
