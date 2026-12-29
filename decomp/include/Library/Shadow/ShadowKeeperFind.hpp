#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00420008;
namespace al { class SphereHitInfo; }
namespace nn { namespace os { class CriticalSection; } }

namespace al { void constructSphereHitInfo(al::SphereHitInfo* hitInfo); } // 0024CD40
namespace nw { namespace snd { namespace internal { void unlockDriverCommand(void* lock); } } } // 0024CD94
namespace nw { namespace snd { namespace internal { void lockDriverCommand(void* lock); } } } // 0024CDF8
namespace al { void separateScalarAndDirection(f32* scalar, sead::Vector3f* direction, const sead::Vector3f& vec); } // 0024CE68
void nngxValidateState(s32 mask, bool isValid); // 0024CEE8

extern nn::os::CriticalSection sDriverCommandLock;
extern S_00420008* data_00420008;
