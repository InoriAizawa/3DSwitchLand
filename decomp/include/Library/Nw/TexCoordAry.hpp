#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class TexCoordAry; } }
namespace nw { namespace lyt { class TexCoordQuad; } }

// 0x8 bytes, as far as is known
class nw::lyt::TexCoordAry
{
public:
    TexCoordAry(); // 002B9974
    void reserve(s32 capacity); // 002B98F8
    void copy(void* texCoords, s32 num); // 002B9864

    u8 mCapacity; // 0
    u8 mNum; // 1
    u8 unk2[0x2];
    nw::lyt::TexCoordQuad* mTexCoords; // 4
};
