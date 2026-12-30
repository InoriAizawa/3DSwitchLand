#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace gfx { class MatrixPose; } }
namespace nw { namespace os { class IAllocator; } }

// 0x10 bytes, as far as is known
class nw::gfx::MatrixPose
{
public:
    nw::os::IAllocator* mAllocator; // 0
    sead::Matrix34f* mBegin; // 4
    sead::Matrix34f* mEnd; // 8
    u32 mCapacity; // C
};
