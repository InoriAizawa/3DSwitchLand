#pragma once

#include "Types.hpp"

namespace nn { namespace cec { class BoxName; } }

// The box's title id in hexadecimal.
// 0x10 bytes, as far as is known
class nn::cec::BoxName
{
public:
    s32 parseTitleId(); // 0023C394

    char mCharacters[16]; // 0
};
