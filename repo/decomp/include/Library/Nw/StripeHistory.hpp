#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class StripeHistory; } }

// 0x4c bytes, as far as is known
class nw::eft::StripeHistory
{
public:
    StripeHistory(); // 002EC5D0

    sead::Vector3f mPosition; // 0
    f32 mScale; // C
    sead::Matrix34f mEmitterMatrixSRT; // 10
    sead::Vector3f mDirection; // 40
};
