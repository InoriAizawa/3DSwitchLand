#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nn { namespace math { class MTX33; } }

// 0x24 bytes, as far as is known
class nn::math::MTX33
{
public:
    f32 m[9]; // 0
};

namespace nw { namespace math { void VEC3Transform(sead::Vector3f* out, nn::math::MTX33* mtx, sead::Vector3f* vec); } } // 0022F5A8
namespace nw { namespace math { void MTX34RotXYZRad(sead::Matrix34f* out, f32 x, f32 y, f32 z); } } // 0022F5DC
namespace nw { namespace math { void MTX34ToMTX33(nn::math::MTX33* out, sead::Matrix34f* mtx); } } // 0022F7DC
