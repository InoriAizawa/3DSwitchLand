#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class TexSrt; } }

// 0x14 bytes, as far as is known
class nw::lyt::TexSrt
{
public:
    sead::Vector2f mTranslate; // 0
    f32 mRotate; // 8
    sead::Vector2f mScale; // C
};
